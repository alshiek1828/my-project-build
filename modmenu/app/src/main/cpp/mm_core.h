#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MM_ESP_MAX_PLAYERS 32
#define MM_ESP_SKEL_POINTS 18
#define MM_ESP_NAME_LEN 24

typedef struct {
    float x1, y1, x2, y2;
    float head_x, head_y;
    float dist;
    float hp;
    int flags;
    float skel[MM_ESP_SKEL_POINTS * 2];
    char name[MM_ESP_NAME_LEN];
} MmEspEntry;

#define MM_FLAG_AIM_TARGET 1
#define MM_FLAG_LOCAL 2
#define MM_FLAG_DEAD 4
#define MM_FLAG_NPC 8
#define MM_FLAG_BULLET 16

typedef struct {
    int count;
    int screen_w, screen_h;
    float fov_cx, fov_cy, fov_r;
    float aim_x, aim_y;
    int aim_active;
    MmEspEntry entries[MM_ESP_MAX_PLAYERS];
} MmSnapshot;

#define MM_ESP_HEADER_FLOATS 9
#define MM_ESP_RECORD_FLOATS (9 + MM_ESP_SKEL_POINTS * 2 + MM_ESP_NAME_LEN)
#define MM_ESP_MAX_FLOATS (MM_ESP_HEADER_FLOATS + MM_ESP_MAX_PLAYERS * MM_ESP_RECORD_FLOATS)

#define MM_MAX_FEATURES 64
#define MM_KEY_LEN 40

int mm_core_init(void);

void mm_set_feature(const char *key, bool on);
bool mm_feature(const char *key);
void mm_set_float(const char *key, float value);
float mm_get_float(const char *key, float fallback);

void mm_action(const char *key);
int mm_take_actions(char out[][MM_KEY_LEN], int max);

void mm_set_maintenance(int on);
int mm_in_maintenance(void);

int mm_snapshot(MmSnapshot *out);

const char *mm_status(void);

#ifdef __cplusplus
}
#endif
