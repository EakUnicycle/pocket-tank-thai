/* version.h - the tank's release number, the one place it lives.
 *
 * This source tree is being prepared as V1.0.0 ALPHA at the user's request.
 * The ALPHA stage is intentionally retained: 1.0.0 here is a release-number
 * choice, not a claim that the firmware has reached a stable release.
 *
 * The packed number remains four bytes (major.minor.patch.hotfix) because
 * both OTA manifests and saved_release use this exact ordering. The Git build
 * id remains available through version_port_string() for diagnostics even
 * when the ES3C28P Settings page shows the chip's factory MAC instead. */
#ifndef VERSION_H
#define VERSION_H
#include <string.h>

#define PT_RELEASE_MAJOR 1
#define PT_RELEASE_MINOR 0
#define PT_RELEASE_PATCH 0
#define PT_RELEASE_HOTFIX 0                    /* a fourth part (2026-10-21): a fix between patches - 0.3.8.1 - that
                                                  must not burn the next number. 0 = none, and the string has three parts */
#define PT_RELEASE       "1.0.0"
#define PT_RELEASE_STAGE "alpha"               /* deliberately remains ALPHA */
/* the packed number the tank compares (update.c newer(), the save's stamp):
 * a byte each, major.minor.patch.hotfix. Until 0.3.8 it was three bytes
 * (major << 16 | minor << 8 | patch): every four-byte number is larger than
 * every three-byte one, so a tank on 0.3.8 (0x000308) sees 0.3.8.1
 * (0x00030801) as newer, and 0.3.9 (0x00030900) ranks above both. A manifest's
 * min_from under 0x10000 is read as the old packing (update.c). Any line that
 * merges this forward (0.4) takes the four bytes with it, or its 0.4.0 would
 * rank below 0.3.8.1. tools/make_ota_manifest.py packs the same way. */
#define PT_RELEASE_NUM   ((PT_RELEASE_MAJOR << 24) | (PT_RELEASE_MINOR << 16) | (PT_RELEASE_PATCH << 8) | PT_RELEASE_HOTFIX)

/* the model this build ships with (model/out/model_q4.bin): its tag, byte
 * length and sha256. The tank's model trailer (firmware/main/model_trailer.c)
 * is healed from these at boot when a cable install left none, and an
 * update manifest naming another model tag says "needs the cable" until the
 * model path lands (docs/OTA.md, phase two). tools/model_trailer.py --check
 * refuses a release whose model file disagrees with these. */
#define PT_MODEL_TAG     "v3m"
#define PT_MODEL_LEN     7557640u
#define PT_MODEL_SHA256  "50bed3e16a6b11f3496dde21d8784da9067f40ec9f0a77cf97f60a95acb80f6b"

/* the board this build is for (2026-10-02: 0.3.0 ships three - docs/BOARDS.md).
 * One source tree, one release number, but an image per board: a tank fetches
 * its own board's update manifest (latest-<PT_BOARD>.json), refuses a manifest
 * that names another board, and refuses an image whose board marker
 * (firmware/main/net_port_esp.c, right after the app descriptor) is not its
 * own. The installer offers one manifest per board. PT_BOARD is a file-name
 * safe id; PT_BOARD_NAME is the maker's name for it. */
#if defined(TANK_ROUND)
#define PT_BOARD         "round175c"
#define PT_BOARD_NAME    "ESP32-S3-Touch-AMOLED-1.75C"
#elif defined(TANK_WATCH)
#define PT_BOARD         "watch206"
#define PT_BOARD_NAME    "ESP32-S3-Touch-AMOLED-2.06"
#elif defined(CONFIG_POCKET_TANK_WST_320X240)
/* (this fork) the Waveshare ESP32-S3-Touch-LCD-2, the second 320 x 240 board (2026-10-08) */
#define PT_BOARD         "wst_320x240"
#define PT_BOARD_NAME    "ESP32-S3-Touch-LCD-2"
#elif defined(CONFIG_POCKET_TANK_320X240)
/* (this fork) the CYD, and the sim's 320 x 240 world, which names no board */
#define PT_BOARD         "cyd_320x240"
#define PT_BOARD_NAME    "ES3C28P"
#elif defined(TANK_SQUARE)
#define PT_BOARD         "square216"
#define PT_BOARD_NAME    "ESP32-S3-Touch-AMOLED-2.16"
#else
#define PT_BOARD         "amoled18"
#define PT_BOARD_NAME    "ESP32-S3-Touch-AMOLED-1.8"
#endif
/* a board id in the keeper's words, for the glass (0.3.9.3: the WRONG VERSION
 * card, a board's own version offered by CHECK FOR UPDATES); NULL = unknown */
static inline const char *pt_board_words(const char *id) {
    if (!id) return NULL;
    return !strcmp(id, "amoled18") ? "1.8 INCH" : !strcmp(id, "round175c") ? "1.75 ROUND" :
           !strcmp(id, "watch206") ? "2.06 WATCH" : !strcmp(id, "square216") ? "2.16 SQUARE" : NULL;
}
#define PT_BOARD_MAGIC   "PTBOARD"             /* the image's board marker begins with these 8 bytes (with the NUL) */
#define PT_BOARD_MARKER_OFFSET 0x120           /* ... at this offset in the app image: the image header (24) + the
                                                  first segment's header (8) + esp_app_desc_t (256) */

#endif
