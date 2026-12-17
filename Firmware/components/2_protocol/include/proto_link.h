/* Board <-> PC app, version 3: one message per line, fields separated by TAB,
 * UTF-8 (NFC). Full list: .document/pc_protocol_v3.md.
 * App -> board: auth, time, music, cover_*, pc, gpu, tile, icon_*, volume,
 *   alarm_set, alarm_del, alarm_stop, keep_on, ota_*.
 * Board -> app: hello, auth_ok, auth_fail, screen, key, seek, launch, volume,
 *   alarm_begin, alarm, alarm_end, alarm_ring, alarm_stop, alarm_error, keep_on,
 *   ota_ready, ota_ack, ota_done, ota_error.
 * Hardware independent: bytes in, structures out. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PROTO_VERSION       3
#define PROTO_LINE_MAX      1400
#define PROTO_TEXT_MAX      128
#define PROTO_ID_MAX        33 /* 32 characters and the terminator */
#define PROTO_COVER_SIDE    88
#define PROTO_COVER_BYTES   (PROTO_COVER_SIDE * PROTO_COVER_SIDE * 2)
#define PROTO_ICON_SIDE     48
#define PROTO_ICON_BYTES    (PROTO_ICON_SIDE * PROTO_ICON_SIDE * 3) /* RGB565 plane, alpha plane */
#define PROTO_TILES         7
#define PROTO_ALARM_SLOTS   8
#define PROTO_LABEL_CHARS   24
#define PROTO_LABEL_BYTES   73 /* 72 bytes and the terminator */
#define PROTO_SHA256_CHARS  64
#define PROTO_OTA_CHUNK     960

typedef enum {
    PROTO_MSG_NONE,
    PROTO_MSG_AUTH,
    PROTO_MSG_TIME,
    PROTO_MSG_MUSIC,
    PROTO_MSG_PC,
    PROTO_MSG_GPU,
    PROTO_MSG_COVER_BEGIN,
    PROTO_MSG_COVER_DATA,
    PROTO_MSG_COVER_END,
    PROTO_MSG_VOLUME,
    PROTO_MSG_TILE,
    PROTO_MSG_ICON_BEGIN,
    PROTO_MSG_ICON_DATA,
    PROTO_MSG_ICON_END,
    PROTO_MSG_ALARM_SET,
    PROTO_MSG_ALARM_DEL,
    PROTO_MSG_ALARM_STOP,
    PROTO_MSG_KEEP_ON,
    PROTO_MSG_OTA_BEGIN,
    PROTO_MSG_OTA_DATA,
    PROTO_MSG_OTA_END,
    PROTO_MSG_OTA_ABORT,
} proto_msg_type_t;

typedef struct {
    proto_msg_type_t type;
    const char *base64; /* cover, icon and ota data; points into the parsed line */
    union {
        char token[PROTO_ID_MAX]; /* auth */
        struct {
            int64_t epoch_utc;
            int offset_minutes;
        } time;
        struct {
            char title[PROTO_TEXT_MAX];
            char artist[PROTO_TEXT_MAX];
            int position_s;
            int length_s;
            bool playing;
        } music;
        struct { /* -1: the PC cannot read it */
            int cpu_load, cpu_temp, gpu_temp, gpu_load, ram_load, disk_load;
        } pc;
        struct { /* -1: the PC cannot read it */
            char name[PROTO_TEXT_MAX];
            int load, temp, vram_used_mb, vram_total_mb, core_mhz, fan_percent, power_w;
        } gpu;
        char cover_id[PROTO_ID_MAX]; /* cover_begin; empty if none was sent */
        struct {
            int level;
            bool muted;
        } volume;
        struct {
            int slot; /* tile, icon_begin */
            char id[PROTO_ID_MAX];
            char title[PROTO_TEXT_MAX];
        } tile;
        struct {
            int slot;
            int hour, minute, days;
            bool enabled;
            bool label_fits; /* at most PROTO_LABEL_CHARS characters */
            char label[PROTO_LABEL_BYTES];
        } alarm; /* alarm_set; alarm_del and alarm_stop use slot only */
        bool keep_on;
        struct {
            uint32_t size;
            char sha256[PROTO_SHA256_CHARS + 1];
        } ota;
    };
} proto_msg_t;

/* Collects bytes into lines; the caller owns it (put it in PSRAM). */
typedef struct {
    size_t length;
    bool overflow;
    char line[PROTO_LINE_MAX];
} proto_line_t;

/* Add one byte; returns the finished line (without CR/LF) or NULL. */
char *proto_line_push(proto_line_t *buffer, char byte);
/* Parse a line in place; false if it is not a protocol frame. */
bool proto_link_parse(char *line, proto_msg_t *message);
/* Decode one base64 chunk at *offset; false on bad data or overflow. */
bool proto_link_decode(const char *base64, uint8_t *out, size_t capacity, size_t *offset);
/* Build "verb<TAB>argument\n", or "verb\n" when argument is NULL; returns the
 * length, 0 if it does not fit. The argument may hold further TABs. */
size_t proto_link_format(char *out, size_t size, const char *verb, const char *argument);
