/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Leonid Moiseichuk
 * SPDX-FileCopyrightText: 2026 MediaCutlet
 * MediaCutlet's are a few lines from upstream's MIT releases (v0.3.9.2 and
 * earlier); LICENSE-MIT-CYD says which.
 */
/* sleep_setting.c - see sleep_setting.h. */
#include "sleep_setting.h"
#include "render.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"

#ifdef SLEEP_SETTING_ROW
static const char *TAG = "sleep";
/* the build's Kconfig mode, the factory default: what the tank does until
   the keeper picks a segment */
#if defined(CONFIG_POCKET_TANK_CYD_320X240) && CONFIG_POCKET_TANK_CYD_320X240
    /* ES3C28P: LIGHT remains in the engine but is not offered until users can
       enter sleep conveniently with the board inside its case. */
    #if CONFIG_POCKET_TANK_SLEEP_NONE
    #define SLEEP_SETTING_DEFAULT SET_SLEEP_NEVER
    #else
    #define SLEEP_SETTING_DEFAULT SET_SLEEP_SCREEN
    #endif
#else
    #if CONFIG_POCKET_TANK_SLEEP_NONE
    #define SLEEP_SETTING_DEFAULT SET_SLEEP_NEVER
    #elif CONFIG_POCKET_TANK_SLEEP_SCREEN
    #define SLEEP_SETTING_DEFAULT SET_SLEEP_SCREEN
    #else
    #define SLEEP_SETTING_DEFAULT SET_SLEEP_LIGHT
    #endif
#endif
static int s_choice = SLEEP_SETTING_DEFAULT;
static bool s_saved;                     /* s_choice came from NVS or the row, not from the build */

static bool valid(int choice) {
#if defined(CONFIG_POCKET_TANK_CYD_320X240) && CONFIG_POCKET_TANK_CYD_320X240
    return choice == SET_SLEEP_NEVER || choice == SET_SLEEP_SCREEN;
#else
    return choice == SET_SLEEP_NEVER || choice == SET_SLEEP_SCREEN || choice == SET_SLEEP_LIGHT;
#endif
}
void sleep_setting_init(void) {
    nvs_handle_t h; uint8_t v;
    if (nvs_open("tank", NVS_READONLY, &h) != ESP_OK) return;
    esp_err_t err = nvs_get_u8(h, "sleep", &v);
    nvs_close(h);
#if defined(CONFIG_POCKET_TANK_CYD_320X240) && CONFIG_POCKET_TANK_CYD_320X240
    /* A saved LIGHT choice from an older CYD build is no longer exposed.
       Preserve the user's choice as SCREEN, and persist the safe replacement. */
    if (err == ESP_OK && v == SET_SLEEP_LIGHT) {
        s_choice = SET_SLEEP_SCREEN; s_saved = true;
        sleep_setting_save();
        ESP_LOGW(TAG, "saved LIGHT choice migrated to SCREEN on ES3C28P");
        return;
    }
#endif
    /* An invalid/unsupported value leaves the build default in place. */
    if (err == ESP_OK && valid(v)) { s_choice = v; s_saved = true; }
}
void sleep_setting_save(void) {
    /* only a choice the keeper made: the build's default is not written, so
       a later build with another default still brings its own */
    if (!s_saved) return;
    nvs_handle_t h;
    if (nvs_open("tank", NVS_READWRITE, &h) != ESP_OK) return;
    nvs_set_u8(h, "sleep", (uint8_t)s_choice); nvs_commit(h); nvs_close(h);
}
int sleep_setting(void) { return s_choice; }
bool sleep_setting_saved(void) { return s_saved; }
void sleep_setting_set(int choice) {
    if (!valid(choice)) return;
    s_choice = choice; s_saved = true; sleep_setting_save();
    if (choice == SET_SLEEP_NEVER) ESP_LOGI(TAG, "NEVER: every way into sleep is ignored, the tank never goes dark");
    else if (choice == SET_SLEEP_SCREEN) ESP_LOGI(TAG, "SCREEN: a sleep goes dark, the chip awake between looks");
    else ESP_LOGI(TAG, "LIGHT: a sleep goes dark, light-sleeping between looks (awake while a USB host is attached)");
}
#else
/* no row (an AMOLED board, or a 320x240 board built for deepsleep): the build decides */
void sleep_setting_init(void) { }
void sleep_setting_save(void) { }
int sleep_setting(void) { return -1; }
bool sleep_setting_saved(void) { return false; }
void sleep_setting_set(int choice) { (void)choice; }
#endif
