// Setup codes as pictures (port/settings/features/code_cards.cpp; Experimental: lab "code_pictures"): a code
// (a settings preset's, a randomizer permalink, a level's) shown as a small paper card with a QR code on it, to
// scan with a phone's camera or to save as a PNG for a chat. The QR code holds the code's text exactly as
// Copy gives it, so whatever reads it pastes it where codes go. Nothing is sent anywhere.
//
// Tests: $TTYD_CODE_CARD_TEST=<file>: the first card shown also written there as its PNG, logged
// "[codecard] <id>: <n>x<n> modules, <bytes> bytes written to <file>" (or "too long for a picture").
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace codecard {

// The full page and the launcher: a "Show as a picture" button (id: the place's own, "preset", "permalink",
// "level"). Pressed, code() is asked once and the card opens in a window over the page: Save the picture...
// (where the system has a save dialog), Copy the code, Close (B, Escape and a click outside close it too).
void button(const char* id, const std::function<std::string()>& code, bool small = false);

// The Start menu: a page of the game's windows with the card's QR code; A saves the picture (where the system
// has a save dialog), X copies the code, B goes back. title: English.
void openPage(const char* title, const std::string& code);

// The card as a PNG, empty when the code is too long for a QR code (about 2,900 letters).
std::vector<uint8_t> png(const std::string& code);

} // namespace codecard
