#ifndef PORT_SUPERLUIGI_LANG_H
#define PORT_SUPERLUIGI_LANG_H

/* Message helpers for Luigi's partners (tag overrides and runtime song/prompt strings). */
#ifdef __cplusplus
extern "C" {
#endif

void portSlSetMessage(const char* tag, const char* text);
const char* portSlTagText(const char* tag, const char* english);

#ifdef __cplusplus
}
#endif

#endif
