#ifndef PORT_REMAKE_TEXT_LANG_H
#define PORT_REMAKE_TEXT_LANG_H

/* Language > Text from the remake (GitHub #73): reads game messages from the player's own linked Switch remake
 * (port/include/port/remake_text.h) in the game's current text language. Off by default; greyed until a remake is
 * linked. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_REMAKE_TEXT_LANG_KEY "remake_text_lang"

/* msgdrv.c msgSearch: when enabled and the remake is linked, looks up tag in the remake's MSBT files (caching
 * hits in portModsSetMessage and misses in memory) and returns the game-encoded string, or NULL to keep the disc's. */
const char* portRemakeTextLangMsg(const char* tag, const char* langDir, int lang);

#ifdef __cplusplus
}
#endif

#endif
