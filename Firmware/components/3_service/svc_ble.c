#include <string.h>
#include "esp_check.h"
#include "esp_log.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "svc_ble.h"

#define SVC_BLE_APPEARANCE_HID 0x03C0
#define SVC_BLE_UUID_HID       0x1812

void ble_store_config_init(void); /* NimBLE has no public header for it */

static const char *TAG = "svc_ble";
static svc_ble_rx_t s_rx;
static uint16_t s_connection = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_report_handle;
static uint16_t s_terminal_handle;
static uint8_t s_address_type;
static volatile bool s_enabled;
static volatile bool s_synced;
static uint16_t s_report; /* current consumer usage, 0 = none */

/* One 16-bit consumer usage, report id 1. */
static const uint8_t s_report_map[] = {
    0x05, 0x0C, 0x09, 0x01, 0xA1, 0x01, 0x85, 0x01, 0x15, 0x00, 0x26, 0xFF, 0x03,
    0x19, 0x00, 0x2A, 0xFF, 0x03, 0x75, 0x10, 0x95, 0x01, 0x81, 0x00, 0xC0,
};
static const uint8_t s_hid_info[] = {0x11, 0x01, 0x00, 0x02};
static const uint8_t s_report_reference[] = {0x01, 0x01};
static const uint8_t s_pnp_id[] = {0x02, 0x3A, 0x30, 0x01, 0x00, 0x00, 0x01};

static const ble_uuid128_t s_uart_service = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0, 0x93, 0xF3, 0xA3, 0xB5, 0x01, 0x00, 0x40, 0x6E);
static const ble_uuid128_t s_uart_rx = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0, 0x93, 0xF3, 0xA3, 0xB5, 0x02, 0x00, 0x40, 0x6E);
static const ble_uuid128_t s_uart_tx = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0, 0x93, 0xF3, 0xA3, 0xB5, 0x03, 0x00, 0x40, 0x6E);

static int svc_ble_reply(struct ble_gatt_access_ctxt *context, const void *data, size_t length)
{
    return os_mbuf_append(context->om, data, length) == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
}

/* Read-only values and accepted-but-ignored writes of the HID service. */
static int svc_ble_on_hid(uint16_t connection, uint16_t attribute, struct ble_gatt_access_ctxt *context, void *argument)
{
    static const uint8_t protocol_mode = 1;
    if (context->op == BLE_GATT_ACCESS_OP_READ_DSC) {
        return svc_ble_reply(context, s_report_reference, sizeof(s_report_reference));
    }
    if (context->op != BLE_GATT_ACCESS_OP_READ_CHR) {
        return 0;
    }
    switch (ble_uuid_u16(context->chr->uuid)) {
    case 0x2A4A:
        return svc_ble_reply(context, s_hid_info, sizeof(s_hid_info));
    case 0x2A4B:
        return svc_ble_reply(context, s_report_map, sizeof(s_report_map));
    case 0x2A4D:
        return svc_ble_reply(context, &s_report, sizeof(s_report));
    case 0x2A4E:
        return svc_ble_reply(context, &protocol_mode, 1);
    case 0x2A50:
        return svc_ble_reply(context, s_pnp_id, sizeof(s_pnp_id));
    default:
        return BLE_ATT_ERR_UNLIKELY;
    }
}

static int svc_ble_on_uart(uint16_t connection, uint16_t attribute, struct ble_gatt_access_ctxt *context, void *argument)
{
    if (context->op != BLE_GATT_ACCESS_OP_WRITE_CHR || s_rx == NULL) {
        return 0;
    }
    for (const struct os_mbuf *part = context->om; part != NULL; part = SLIST_NEXT(part, om_next)) {
        s_rx(part->om_data, part->om_len);
    }
    return 0;
}

static const struct ble_gatt_svc_def s_services[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(SVC_BLE_UUID_HID),
        .characteristics = (struct ble_gatt_chr_def[]) {
            {.uuid = BLE_UUID16_DECLARE(0x2A4A), .access_cb = svc_ble_on_hid, .flags = BLE_GATT_CHR_F_READ},
            {.uuid = BLE_UUID16_DECLARE(0x2A4B), .access_cb = svc_ble_on_hid,
             .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_READ_ENC},
            {.uuid = BLE_UUID16_DECLARE(0x2A4C), .access_cb = svc_ble_on_hid, .flags = BLE_GATT_CHR_F_WRITE_NO_RSP},
            {.uuid = BLE_UUID16_DECLARE(0x2A4E), .access_cb = svc_ble_on_hid,
             .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE_NO_RSP},
            {.uuid = BLE_UUID16_DECLARE(0x2A4D), .access_cb = svc_ble_on_hid, .val_handle = &s_report_handle,
             .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_READ_ENC | BLE_GATT_CHR_F_NOTIFY,
             .descriptors = (struct ble_gatt_dsc_def[]) {
                 {.uuid = BLE_UUID16_DECLARE(0x2908), .att_flags = BLE_ATT_F_READ, .access_cb = svc_ble_on_hid},
                 {0},
             }},
            {0},
        },
    },
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180A),
        .characteristics = (struct ble_gatt_chr_def[]) {
            {.uuid = BLE_UUID16_DECLARE(0x2A50), .access_cb = svc_ble_on_hid, .flags = BLE_GATT_CHR_F_READ},
            {0},
        },
    },
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &s_uart_service.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {.uuid = &s_uart_rx.u, .access_cb = svc_ble_on_uart,
             .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP | BLE_GATT_CHR_F_WRITE_ENC},
            {.uuid = &s_uart_tx.u, .access_cb = svc_ble_on_uart, .val_handle = &s_terminal_handle,
             .flags = BLE_GATT_CHR_F_NOTIFY},
            {0},
        },
    },
    {0},
};

static void svc_ble_advertise(void);

static int svc_ble_on_gap(struct ble_gap_event *event, void *argument)
{
    struct ble_gap_conn_desc description;
    switch (event->type) {
    case BLE_GAP_EVENT_CONNECT:
        if (event->connect.status != 0) {
            svc_ble_advertise();
            break;
        }
        s_connection = event->connect.conn_handle;
        ble_gap_security_initiate(s_connection);
        break;
    case BLE_GAP_EVENT_DISCONNECT:
        s_connection = BLE_HS_CONN_HANDLE_NONE;
        svc_ble_advertise();
        break;
    case BLE_GAP_EVENT_ADV_COMPLETE:
        svc_ble_advertise();
        break;
    case BLE_GAP_EVENT_REPEAT_PAIRING:
        /* The host forgot its bond: drop ours and pair again. */
        if (ble_gap_conn_find(event->repeat_pairing.conn_handle, &description) == 0) {
            ble_store_util_delete_peer(&description.peer_id_addr);
        }
        return BLE_GAP_REPEAT_PAIRING_RETRY;
    default:
        break;
    }
    return 0;
}

static void svc_ble_advertise(void)
{
    if (!s_enabled || !s_synced || s_connection != BLE_HS_CONN_HANDLE_NONE || ble_gap_adv_active()) {
        return;
    }
    static const ble_uuid16_t hid = BLE_UUID16_INIT(SVC_BLE_UUID_HID);
    const char *name = ble_svc_gap_device_name();
    const struct ble_hs_adv_fields fields = {
        .flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP,
        .name = (const uint8_t *)name,
        .name_len = strlen(name),
        .name_is_complete = 1,
        .appearance = SVC_BLE_APPEARANCE_HID,
        .appearance_is_present = 1,
        .uuids16 = &hid,
        .num_uuids16 = 1,
        .uuids16_is_complete = 1,
    };
    const struct ble_gap_adv_params parameters = {
        .conn_mode = BLE_GAP_CONN_MODE_UND,
        .disc_mode = BLE_GAP_DISC_MODE_GEN,
    };
    int result = ble_gap_adv_set_fields(&fields);
    if (result == 0) {
        result = ble_gap_adv_start(s_address_type, NULL, BLE_HS_FOREVER, &parameters, svc_ble_on_gap, NULL);
    }
    if (result != 0) {
        ESP_LOGE(TAG, "advertising failed: %d", result);
    }
}

static void svc_ble_on_sync(void)
{
    ble_hs_util_ensure_addr(0);
    ble_hs_id_infer_auto(0, &s_address_type);
    s_synced = true;
    svc_ble_advertise();
}

static void svc_ble_host_task(void *argument)
{
    nimble_port_run();
    nimble_port_freertos_deinit();
}

esp_err_t svc_ble_init(const char *name, svc_ble_rx_t rx)
{
    s_rx = rx;
    ESP_RETURN_ON_ERROR(nimble_port_init(), TAG, "nimble");
    ble_hs_cfg.sync_cb = svc_ble_on_sync;
    ble_hs_cfg.store_status_cb = ble_store_util_status_rr;
    ble_hs_cfg.sm_io_cap = BLE_HS_IO_NO_INPUT_OUTPUT;
    ble_hs_cfg.sm_bonding = 1;
    ble_hs_cfg.sm_sc = 1;
    ble_hs_cfg.sm_our_key_dist = BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
    ble_hs_cfg.sm_their_key_dist = BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
    ble_svc_gap_init();
    ble_svc_gatt_init();
    if (ble_gatts_count_cfg(s_services) != 0 || ble_gatts_add_svcs(s_services) != 0) {
        return ESP_FAIL;
    }
    ble_svc_gap_device_name_set(name);
    ble_svc_gap_device_appearance_set(SVC_BLE_APPEARANCE_HID);
    ble_store_config_init();
    nimble_port_freertos_init(svc_ble_host_task);
    return ESP_OK;
}

void svc_ble_set_enabled(bool enabled)
{
    s_enabled = enabled;
    if (!s_synced) {
        return;
    }
    if (enabled) {
        svc_ble_advertise();
    } else {
        ble_gap_adv_stop();
        if (s_connection != BLE_HS_CONN_HANDLE_NONE) {
            ble_gap_terminate(s_connection, BLE_ERR_REM_USER_CONN_TERM);
        }
    }
}

bool svc_ble_connected(void)
{
    struct ble_gap_conn_desc description;
    return s_connection != BLE_HS_CONN_HANDLE_NONE &&
           ble_gap_conn_find(s_connection, &description) == 0 && description.sec_state.encrypted;
}

void svc_ble_key_hold(uint16_t usage)
{
    if (s_report == usage || !svc_ble_connected()) {
        return;
    }
    s_report = usage;
    struct os_mbuf *packet = ble_hs_mbuf_from_flat(&s_report, sizeof(s_report));
    if (packet != NULL) {
        ble_gatts_notify_custom(s_connection, s_report_handle, packet);
    }
}

void svc_ble_key_tap(uint16_t usage)
{
    svc_ble_key_hold(usage);
    svc_ble_key_hold(0);
}

void svc_ble_send(const char *text, size_t length)
{
    if (!svc_ble_connected()) {
        return;
    }
    size_t chunk = ble_att_mtu(s_connection) - 3;
    for (size_t sent = 0; sent < length; sent += chunk) {
        size_t size = length - sent < chunk ? length - sent : chunk;
        struct os_mbuf *packet = ble_hs_mbuf_from_flat(text + sent, size);
        if (packet == NULL || ble_gatts_notify_custom(s_connection, s_terminal_handle, packet) != 0) {
            break;
        }
    }
}
