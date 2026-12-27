#include "mm_core.h"

#include <cstdio>
#include <cstring>
#include <mutex>

namespace {

struct Feat {
    char key[MM_KEY_LEN];
    bool on;
    float val;
};

Feat g_feat[MM_MAX_FEATURES];
int g_feat_n = 0;
std::mutex g_mu;

char g_actions[16][MM_KEY_LEN];
int g_action_n = 0;

std::atomic<int> g_maint{0};

Feat *slot(const char *k) {
    if (!k) return nullptr;
    for (int i = 0; i < g_feat_n; i++)
        if (!strncmp(g_feat[i].key, k, MM_KEY_LEN - 1)) return &g_feat[i];
    if (g_feat_n >= MM_MAX_FEATURES) return nullptr;
    Feat *f = &g_feat[g_feat_n++];
    snprintf(f->key, MM_KEY_LEN, "%s", k);
    f->on = false;
    f->val = 0.f;
    return f;
}

/* Game-specific writes go here; called once per frame from the tick thread. */
void apply_features(void) {}

}  // namespace

int mm_core_init(void) { return 0; }

void mm_set_feature(const char *key, bool on) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (Feat *f = slot(key)) f->on = on;
}

bool mm_feature(const char *key) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (!key) return false;
    for (int i = 0; i < g_feat_n; i++)
        if (!strncmp(g_feat[i].key, key, MM_KEY_LEN - 1)) return g_feat[i].on;
    return false;
}

void mm_set_float(const char *key, float value) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (Feat *f = slot(key)) f->val = value;
}

float mm_get_float(const char *key, float fallback) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (!key) return fallback;
    for (int i = 0; i < g_feat_n; i++)
        if (!strncmp(g_feat[i].key, key, MM_KEY_LEN - 1)) return g_feat[i].val;
    return fallback;
}

void mm_action(const char *key) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (!key || g_action_n >= 16) return;
    snprintf(g_actions[g_action_n++], MM_KEY_LEN, "%s", key);
}

int mm_take_actions(char out[][MM_KEY_LEN], int max) {
    std::lock_guard<std::mutex> lk(g_mu);
    int n = g_action_n < max ? g_action_n : max;
    for (int i = 0; i < n; i++) memcpy(out[i], g_actions[i], MM_KEY_LEN);
    g_action_n = 0;
    return n;
}

void mm_set_maintenance(int on) { g_maint.store(on ? 1 : 0); }
int mm_in_maintenance(void) { return g_maint.load(); }

int mm_snapshot(MmSnapshot *out) {
    if (!out) return 0;
    memset(out, 0, sizeof(*out));
    out->count = 0;
    apply_features();
    return 0;
}

const char *mm_status(void) {
    static char buf[160];
    std::lock_guard<std::mutex> lk(g_mu);
    snprintf(buf, sizeof buf, "menu ready - %d features - esp off", g_feat_n);
    return buf;
}
