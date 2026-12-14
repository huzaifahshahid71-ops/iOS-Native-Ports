/* Paper Cut's own letters on the headless build: port/settings/font_ext.cpp is in ttyd_settings, Aurora's only, so
 * no letter is ever made here (the game's text keeps its single-byte path); these only let msgdrv.c and
 * text_letters_pc.c link. */
#include "port/font_ext.h"

int portFontExtLead(unsigned c) {
    (void)c;
    return 0;
}
int portFontExtSlot(uint32_t code) {
    (void)code;
    return -1;
}
unsigned portFontExtCodepoint(int slot) {
    (void)slot;
    return 0;
}
int portFontExtEncode(unsigned codepoint, char out[2]) {
    (void)codepoint; (void)out;
    return 0;
}
int portFontExtWidth(int slot) {
    (void)slot;
    return 0;
}
int portFontExtBind(int slot, PortFontExtQuad* out) {
    (void)slot; (void)out;
    return 0;
}
void portFontExtNewFont(void) {}
