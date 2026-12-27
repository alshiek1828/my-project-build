#include <jni.h>
#include <string.h>

#include "mm_core.h"

JNIEXPORT jint JNICALL
Java_com_mod_menu_NativeBridge_nativeInit(JNIEnv *env, jclass clazz) {
    (void) env; (void) clazz;
    return mm_core_init();
}

JNIEXPORT void JNICALL
Java_com_mod_menu_NativeBridge_nativeSetFeature(JNIEnv *env, jclass clazz, jstring key, jboolean on) {
    (void) clazz;
    if (!key) return;
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    if (!k) return;
    mm_set_feature(k, on == JNI_TRUE);
    (*env)->ReleaseStringUTFChars(env, key, k);
}

JNIEXPORT void JNICALL
Java_com_mod_menu_NativeBridge_nativeSetFloat(JNIEnv *env, jclass clazz, jstring key, jfloat value) {
    (void) clazz;
    if (!key) return;
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    if (!k) return;
    mm_set_float(k, value);
    (*env)->ReleaseStringUTFChars(env, key, k);
}

JNIEXPORT void JNICALL
Java_com_mod_menu_NativeBridge_nativeAction(JNIEnv *env, jclass clazz, jstring key) {
    (void) clazz;
    if (!key) return;
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    if (!k) return;
    mm_action(k);
    (*env)->ReleaseStringUTFChars(env, key, k);
}

JNIEXPORT jstring JNICALL
Java_com_mod_menu_NativeBridge_nativeStatus(JNIEnv *env, jclass clazz) {
    (void) clazz;
    return (*env)->NewStringUTF(env, mm_status());
}

JNIEXPORT jint JNICALL
Java_com_mod_menu_NativeBridge_nativeSnapshot(JNIEnv *env, jclass clazz, jfloatArray out) {
    (void) clazz;
    if (!out) return 0;
    MmSnapshot snap;
    int n = mm_snapshot(&snap);
    if ((*env)->GetArrayLength(env, out) < MM_ESP_HEADER_FLOATS) return 0;
    jfloat buf[MM_ESP_MAX_FLOATS];
    int w = 0;
    buf[w++] = (jfloat) snap.count;
    buf[w++] = (jfloat) snap.screen_w;
    buf[w++] = (jfloat) snap.screen_h;
    buf[w++] = snap.fov_cx;
    buf[w++] = snap.fov_cy;
    buf[w++] = snap.fov_r;
    buf[w++] = (jfloat) snap.aim_active;
    buf[w++] = snap.aim_x;
    buf[w++] = snap.aim_y;
    int count = snap.count;
    if (count > MM_ESP_MAX_PLAYERS) count = MM_ESP_MAX_PLAYERS;
    for (int i = 0; i < count; i++) {
        const MmEspEntry *e = &snap.entries[i];
        if (w + MM_ESP_RECORD_FLOATS > MM_ESP_MAX_FLOATS) break;
        buf[w++] = e->x1;
        buf[w++] = e->y1;
        buf[w++] = e->x2;
        buf[w++] = e->y2;
        buf[w++] = e->head_x;
        buf[w++] = e->head_y;
        buf[w++] = e->dist;
        buf[w++] = e->hp;
        buf[w++] = (jfloat) e->flags;
        for (int b = 0; b < MM_ESP_SKEL_POINTS * 2; b++) buf[w++] = e->skel[b];
        for (int c = 0; c < MM_ESP_NAME_LEN; c++) buf[w++] = (jfloat) (unsigned char) e->name[c];
    }
    (*env)->SetFloatArrayRegion(env, out, 0, (jsize) w, buf);
    return n;
}

JNIEXPORT void JNICALL
Java_com_mod_menu_NativeBridge_nativeMaintenance(JNIEnv *env, jclass clazz, jboolean on) {
    (void) env; (void) clazz;
    mm_set_maintenance(on == JNI_TRUE);
}
