/* The second screen's Java side (port/android/.../TtydCompanion.java): its
 * native methods, on the app's UI thread. The snapshot is read as text and a
 * tap only joins the queue the game reads as input (port/include/port/companion.h). */
#include <jni.h>
#include <stdlib.h>
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/tr.h"

JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_enabled(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return portCompanionSetting() != 0;
}

JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_setActive(JNIEnv* env, jclass cls, jboolean active) {
    (void)env;
    (void)cls;
    portCompanionSetActive(active ? 1 : 0);
}

JNIEXPORT jstring JNICALL Java_dev_ttyd_port_TtydCompanion_snapshot(JNIEnv* env, jclass cls) {
    static char sText[32768]; /* the area map's rooms and ways too */
    (void)cls;
    portCompanionText(sText, sizeof(sText));
    return (*env)->NewStringUTF(env, sText);
}

JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_tap(JNIEnv* env, jclass cls, jint kind, jint arg, jint target) {
    (void)env;
    (void)cls;
    portCompanionTap(kind, arg, target);
}

JNIEXPORT jstring JNICALL Java_dev_ttyd_port_TtydCompanion_tr(JNIEnv* env, jclass cls, jstring english) {
    const char* en;
    jstring out;
    (void)cls;
    if (english == NULL) {
        return NULL;
    }
    en = (*env)->GetStringUTFChars(env, english, NULL);
    if (en == NULL) {
        return english;
    }
    out = (*env)->NewStringUTF(env, portTr(en)); /* made before en is let go: it may be en itself */
    (*env)->ReleaseStringUTFChars(env, english, en);
    return out;
}

/* --- the second screen's Start menu (port/include/port/companion_menu.h) --- */

JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_menuReady(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return portCompanionMenuReady() != 0;
}

/* The picture into out (ARGB, menuPictureSize's width x height: the Start menu's 640 x 480, the dashboard its own
 * shape, port/companion_dash.h) when newer than seen; returns its serial (0: none yet). */
static int sPicW = PORT_COMPANION_MENU_WIDTH, sPicH = PORT_COMPANION_MENU_HEIGHT, sPicDash;

JNIEXPORT jint JNICALL Java_dev_ttyd_port_TtydCompanion_menuPicture(JNIEnv* env, jclass cls, jintArray out, jint seen) {
    static unsigned char sRgba[PORT_COMPANION_PICTURE_MAX_BYTES];
    static jint sArgb[PORT_COMPANION_PICTURE_MAX_BYTES / 4];
    unsigned now = (unsigned)seen;
    unsigned serial;
    int i, w = 0, h = 0, dash = 0;
    (void)cls;
    serial = portCompanionMenuPictureEx(sRgba, (int)sizeof(sRgba), &w, &h, &dash, &now);
    if (serial != 0 && now != (unsigned)seen && out != NULL && w > 0 && h > 0 &&
        (*env)->GetArrayLength(env, out) >= w * h) {
        sPicW = w;
        sPicH = h;
        sPicDash = dash;
        for (i = 0; i < w * h; i++) {
            const unsigned char* p = sRgba + i * 4;
            sArgb[i] = (jint)(0xFF000000u | ((unsigned)p[0] << 16) | ((unsigned)p[1] << 8) | p[2]);
        }
        (*env)->SetIntArrayRegion(env, out, 0, w * h, sArgb);
    }
    return (jint)serial;
}

/* the last picture menuPicture gave: (width << 16) | height, and the dashboard's (no buttons under it: its own) */
JNIEXPORT jint JNICALL Java_dev_ttyd_port_TtydCompanion_menuPictureSize(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return (jint)((sPicW << 16) | sPicH);
}

JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_menuPictureDash(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return sPicDash != 0;
}

JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_menuTap(JNIEnv* env, jclass cls, jfloat x, jfloat y) {
    (void)env;
    (void)cls;
    portCompanionMenuTap(x, y);
}

JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_menuButton(JNIEnv* env, jclass cls, jint button) {
    (void)env;
    (void)cls;
    portCompanionMenuButton(button);
}

/* The Lab second_screen_controls: a finger down (0), moved (1), lifted (2) on the picture (0-1 across). */
JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_menuTouch(JNIEnv* env, jclass cls, jint phase, jfloat x, jfloat y) {
    (void)env;
    (void)cls;
    portCompanionMenuTouch(phase, x, y);
}

/* Touch as presses, moves and lifts (the Lab on); else taps. */
JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_touchMode(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return portCompanionTouchMode() != 0;
}

/* The buttons under the picture shown (port/companion.h's portCompanionButtonsShown). */
JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_buttonsShown(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return portCompanionButtonsShown() != 0;
}

/* Tests: $TTYD_COMPANION_ANY_DISPLAY=1 (env.txt) takes any second display that
 * can show a presentation, such as the emulator's (not built in), for
 * tools/port/android_dualscreen_test.py. */
JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_anyDisplay(JNIEnv* env, jclass cls) {
    const char* v = getenv("TTYD_COMPANION_ANY_DISPLAY");
    (void)env;
    (void)cls;
    return v != NULL && atoi(v) != 0;
}

/* The device has a second display of its own: the setting shows. */
JNIEXPORT void JNICALL Java_dev_ttyd_port_TtydCompanion_setDualScreen(JNIEnv* env, jclass cls, jboolean dual) {
    (void)env;
    (void)cls;
    portCompanionSetDualScreen(dual ? 1 : 0);
}

/* Second screen background: black (1) or the purple (0) behind the menu (GitHub #67). */
JNIEXPORT jboolean JNICALL Java_dev_ttyd_port_TtydCompanion_blackBackground(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
    return portCompanionBlackBackground() != 0;
}
