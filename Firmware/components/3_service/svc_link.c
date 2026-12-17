#include <unistd.h>
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "proto_link.h"
#include "svc_link.h"

static const char *TAG = "svc_link";
static SemaphoreHandle_t s_lock;
static volatile int s_client = -1;
static svc_link_line_t s_on_line;
static svc_link_event_t s_on_connect;
static svc_link_event_t s_on_close;

static void svc_link_serve(int client, proto_line_t *line)
{
    char chunk[256];
    for (;;) {
        int length = recv(client, chunk, sizeof(chunk), 0);
        if (length <= 0) {
            return;
        }
        for (int i = 0; i < length; i++) {
            char *complete = proto_line_push(line, chunk[i]);
            if (complete != NULL) {
                s_on_line(complete);
            }
        }
    }
}

static void svc_link_task(void *argument)
{
    proto_line_t *line = heap_caps_calloc(1, sizeof(*line), MALLOC_CAP_SPIRAM);
    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    const int reuse = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    const struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(SVC_LINK_PORT),
        .sin_addr.s_addr = htonl(INADDR_ANY),
    };
    if (line == NULL || listener < 0 || bind(listener, (const struct sockaddr *)&address, sizeof(address)) != 0 ||
        listen(listener, 1) != 0) {
        ESP_LOGE(TAG, "cannot listen on %d", SVC_LINK_PORT);
        vTaskDeleteWithCaps(NULL);
    }
    for (;;) {
        int client = accept(listener, NULL, NULL);
        if (client < 0) {
            vTaskDelay(pdMS_TO_TICKS(500));
            continue;
        }
        /* A vanished PC is noticed within about half a minute. */
        const int on = 1, idle = 10, interval = 5, probes = 3;
        setsockopt(client, SOL_SOCKET, SO_KEEPALIVE, &on, sizeof(on));
        setsockopt(client, IPPROTO_TCP, TCP_KEEPIDLE, &idle, sizeof(idle));
        setsockopt(client, IPPROTO_TCP, TCP_KEEPINTVL, &interval, sizeof(interval));
        setsockopt(client, IPPROTO_TCP, TCP_KEEPCNT, &probes, sizeof(probes));
        line->length = 0;
        line->overflow = false;
        s_client = client;
        ESP_LOGI(TAG, "app connected");
        s_on_connect();
        svc_link_serve(client, line);
        xSemaphoreTake(s_lock, portMAX_DELAY);
        s_client = -1;
        close(client);
        xSemaphoreGive(s_lock);
        ESP_LOGI(TAG, "app disconnected");
        s_on_close();
    }
}

esp_err_t svc_link_start(svc_link_line_t on_line, svc_link_event_t on_connect, svc_link_event_t on_close)
{
    s_on_line = on_line;
    s_on_connect = on_connect;
    s_on_close = on_close;
    s_lock = xSemaphoreCreateMutex();
    BaseType_t created = xTaskCreateWithCaps(svc_link_task, "link", 6 * 1024, NULL, 4, NULL, MALLOC_CAP_SPIRAM);
    return created == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}

void svc_link_send(const char *data, size_t length)
{
    if (s_lock == NULL) {
        return;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (s_client >= 0) {
        send(s_client, data, length, MSG_DONTWAIT);
    }
    xSemaphoreGive(s_lock);
}

bool svc_link_connected(void)
{
    return s_client >= 0;
}

void svc_link_drop(void)
{
    if (s_lock == NULL) {
        return;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (s_client >= 0) {
        shutdown(s_client, SHUT_RDWR);
    }
    xSemaphoreGive(s_lock);
}
