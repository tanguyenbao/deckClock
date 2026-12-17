#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mbedtls/base64.h"
#include "proto_link.h"

#define PROTO_FIELDS_MAX 12

char *proto_line_push(proto_line_t *buffer, char byte)
{
    if (byte == '\r') {
        return NULL;
    }
    if (byte != '\n') {
        if (buffer->length < PROTO_LINE_MAX - 1) {
            buffer->line[buffer->length++] = byte;
        } else {
            buffer->overflow = true;
        }
        return NULL;
    }
    bool usable = !buffer->overflow && buffer->length > 0;
    buffer->line[buffer->length] = '\0';
    buffer->length = 0;
    buffer->overflow = false;
    return usable ? buffer->line : NULL;
}

static int proto_link_split(char *line, char *fields[])
{
    int count = 0;
    fields[count++] = line;
    for (char *cursor = line; *cursor != '\0' && count < PROTO_FIELDS_MAX; cursor++) {
        if (*cursor == '\t') {
            *cursor = '\0';
            fields[count++] = cursor + 1;
        }
    }
    return count;
}

static int proto_link_number(const char *text, int low, int high)
{
    long value = strtol(text, NULL, 10);
    return value < low ? low : value > high ? high : (int)value;
}

/* For slots and sizes: the whole field must be a number inside the range. */
static bool proto_link_exact(int *out, const char *text, long low, long high)
{
    char *end;
    long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

/* Copy without cutting a UTF-8 sequence in half. */
static void proto_link_text(char *out, size_t size, const char *text)
{
    size_t length = strlen(text);
    if (length >= size) {
        length = size - 1;
        while (length > 0 && ((unsigned char)text[length] & 0xC0) == 0x80) {
            length--;
        }
    }
    memcpy(out, text, length);
    out[length] = '\0';
}

/* An id is sent back to the app, so a cut one is useless: refuse it instead. */
static bool proto_link_id(char *out, const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length >= PROTO_ID_MAX) {
        return false;
    }
    memcpy(out, text, length + 1);
    return true;
}

static int proto_link_characters(const char *text)
{
    int count = 0;
    for (; *text != '\0'; text++) {
        count += ((unsigned char)*text & 0xC0) != 0x80;
    }
    return count;
}

static bool proto_link_alarm(char *fields[], proto_msg_t *message)
{
    int hour, minute;
    if (!proto_link_exact(&message->alarm.slot, fields[1], 0, PROTO_ALARM_SLOTS - 1) ||
        sscanf(fields[2], "%2d:%2d", &hour, &minute) != 2 || hour < 0 || hour > 23 || minute < 0 || minute > 59 ||
        !proto_link_exact(&message->alarm.days, fields[3], 0, 0x7F)) {
        return false;
    }
    message->alarm.hour = hour;
    message->alarm.minute = minute;
    message->alarm.enabled = fields[4][0] == '1';
    message->alarm.label_fits = proto_link_characters(fields[5]) <= PROTO_LABEL_CHARS &&
                                strlen(fields[5]) < PROTO_LABEL_BYTES;
    proto_link_text(message->alarm.label, sizeof(message->alarm.label), fields[5]);
    return true;
}

/* Verbs without any field. */
static proto_msg_type_t proto_link_bare(const char *line)
{
    static const struct {
        const char *verb;
        proto_msg_type_t type;
    } verbs[] = {
        {"cover_begin", PROTO_MSG_COVER_BEGIN}, {"cover_end", PROTO_MSG_COVER_END},
        {"icon_end", PROTO_MSG_ICON_END},       {"ota_end", PROTO_MSG_OTA_END},
        {"ota_abort", PROTO_MSG_OTA_ABORT},
    };
    for (size_t i = 0; i < sizeof(verbs) / sizeof(verbs[0]); i++) {
        if (strcmp(line, verbs[i].verb) == 0) {
            return verbs[i].type;
        }
    }
    return PROTO_MSG_NONE;
}

bool proto_link_parse(char *line, proto_msg_t *message)
{
    memset(message, 0, sizeof(*message));
    message->type = proto_link_bare(line);
    if (message->type != PROTO_MSG_NONE) {
        return true;
    }
    if (strchr(line, '\t') == NULL) {
        return false;
    }
    char *fields[PROTO_FIELDS_MAX];
    int count = proto_link_split(line, fields);
    const char *verb = fields[0];

    if (strcmp(verb, "cover_data") == 0 && count == 2) {
        message->type = PROTO_MSG_COVER_DATA;
        message->base64 = fields[1];
    } else if (strcmp(verb, "icon_data") == 0 && count == 2) {
        message->type = PROTO_MSG_ICON_DATA;
        message->base64 = fields[1];
    } else if (strcmp(verb, "ota_data") == 0 && count == 2) {
        message->type = PROTO_MSG_OTA_DATA;
        message->base64 = fields[1];
    } else if (strcmp(verb, "auth") == 0 && count == 2 && proto_link_id(message->token, fields[1])) {
        message->type = PROTO_MSG_AUTH;
    } else if (strcmp(verb, "time") == 0 && count == 3) {
        message->type = PROTO_MSG_TIME;
        message->time.epoch_utc = strtoll(fields[1], NULL, 10);
        message->time.offset_minutes = proto_link_number(fields[2], -12 * 60, 14 * 60);
    } else if (strcmp(verb, "cover_begin") == 0 && count == 2) {
        if (!proto_link_id(message->cover_id, fields[1])) {
            message->cover_id[0] = '\0';
        }
        message->type = PROTO_MSG_COVER_BEGIN;
    } else if (strcmp(verb, "music") == 0 && count == 7) {
        /* <album> (field 3) is not shown. */
        message->type = PROTO_MSG_MUSIC;
        proto_link_text(message->music.title, sizeof(message->music.title), fields[1]);
        proto_link_text(message->music.artist, sizeof(message->music.artist), fields[2]);
        message->music.position_s = proto_link_number(fields[4], 0, 359999);
        message->music.length_s = proto_link_number(fields[5], 0, 359999);
        message->music.playing = fields[6][0] == '1';
    } else if (strcmp(verb, "volume") == 0 && count == 3) {
        message->type = PROTO_MSG_VOLUME;
        message->volume.level = proto_link_number(fields[1], 0, 100);
        message->volume.muted = fields[2][0] == '1';
    } else if (strcmp(verb, "pc") == 0 && count == 7) {
        message->type = PROTO_MSG_PC;
        message->pc.cpu_load = proto_link_number(fields[1], -1, 100);
        message->pc.cpu_temp = proto_link_number(fields[2], -1, 150);
        message->pc.gpu_temp = proto_link_number(fields[3], -1, 150);
        message->pc.gpu_load = proto_link_number(fields[4], -1, 100);
        message->pc.ram_load = proto_link_number(fields[5], -1, 100);
        message->pc.disk_load = proto_link_number(fields[6], -1, 100);
    } else if (strcmp(verb, "gpu") == 0 && count == 9) {
        message->type = PROTO_MSG_GPU;
        proto_link_text(message->gpu.name, sizeof(message->gpu.name), fields[1]);
        message->gpu.load = proto_link_number(fields[2], -1, 100);
        message->gpu.temp = proto_link_number(fields[3], -1, 150);
        message->gpu.vram_used_mb = proto_link_number(fields[4], -1, 1000000);
        message->gpu.vram_total_mb = proto_link_number(fields[5], -1, 1000000);
        message->gpu.core_mhz = proto_link_number(fields[6], -1, 100000);
        message->gpu.fan_percent = proto_link_number(fields[7], -1, 100);
        message->gpu.power_w = proto_link_number(fields[8], -1, 10000);
    } else if (strcmp(verb, "tile") == 0 && count == 4 &&
               proto_link_exact(&message->tile.slot, fields[1], 0, PROTO_TILES - 1) &&
               proto_link_id(message->tile.id, fields[2])) {
        message->type = PROTO_MSG_TILE;
        proto_link_text(message->tile.title, sizeof(message->tile.title), fields[3]);
    } else if (strcmp(verb, "icon_begin") == 0 && count == 2 &&
               proto_link_exact(&message->tile.slot, fields[1], 0, PROTO_TILES - 1)) {
        message->type = PROTO_MSG_ICON_BEGIN;
    } else if (strcmp(verb, "alarm_set") == 0 && count == 6 && proto_link_alarm(fields, message)) {
        message->type = PROTO_MSG_ALARM_SET;
    } else if ((strcmp(verb, "alarm_del") == 0 || strcmp(verb, "alarm_stop") == 0) && count == 2 &&
               proto_link_exact(&message->alarm.slot, fields[1], 0, PROTO_ALARM_SLOTS - 1)) {
        message->type = verb[6] == 'd' ? PROTO_MSG_ALARM_DEL : PROTO_MSG_ALARM_STOP;
    } else if (strcmp(verb, "keep_on") == 0 && count == 2) {
        message->type = PROTO_MSG_KEEP_ON;
        message->keep_on = fields[1][0] == '1';
    } else if (strcmp(verb, "ota_begin") == 0 && count == 3 && strlen(fields[2]) == PROTO_SHA256_CHARS) {
        int size;
        if (!proto_link_exact(&size, fields[1], 1, 0x1000000)) {
            return false;
        }
        message->type = PROTO_MSG_OTA_BEGIN;
        message->ota.size = (uint32_t)size;
        memcpy(message->ota.sha256, fields[2], PROTO_SHA256_CHARS + 1);
    } else {
        return false;
    }
    return true;
}

bool proto_link_decode(const char *base64, uint8_t *out, size_t capacity, size_t *offset)
{
    size_t written = 0;
    int result = mbedtls_base64_decode(out + *offset, capacity - *offset, &written,
                                       (const unsigned char *)base64, strlen(base64));
    if (result != 0) {
        return false;
    }
    *offset += written;
    return true;
}

size_t proto_link_format(char *out, size_t size, const char *verb, const char *argument)
{
    int length = argument == NULL ? snprintf(out, size, "%s\n", verb) : snprintf(out, size, "%s\t%s\n", verb, argument);
    return length > 0 && (size_t)length < size ? (size_t)length : 0;
}
