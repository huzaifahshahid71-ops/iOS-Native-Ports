// The guards' copy of a rating letter (C and C++: remake_ui.cpp makes its picture, remake_labels_aurora.c draws it).
// The remake colours a guard's and a Superguard's rating apart from the attacks' (its guard rating text), while the game
// draws both from the same letters (eff_nice.c, a/EFF_nice*-, a/EFF_great*-). A guard's letters are drawn from a copy
// of each letter's texels marked here, so the copy has its own texture-pack name, under which the set has the
// letter in the guards' colours; without the set the copy draws as the letter does.
#pragma once

// CMPR texels (size bytes, DXT1 blocks of 8): the first wholly clear block (three-colour mode, its 16 picks all
// clear) given other equal ends (still three-colour mode, still clear: drawn the same). 1 when marked, 0 when the
// picture has no such block (no guards' copy).
static inline int portRemakeGuardMark(unsigned char* p, int size) {
  int at;
  for (at = 0; at + 8 <= size; at += 8) {
    const unsigned c0 = (unsigned)p[at] << 8 | p[at + 1], c1 = (unsigned)p[at + 2] << 8 | p[at + 3];
    if (c0 <= c1 && p[at + 4] == 0xFF && p[at + 5] == 0xFF && p[at + 6] == 0xFF && p[at + 7] == 0xFF) {
      const unsigned n = c0 == 0x0841 && c1 == 0x0841 ? 0x1082 : 0x0841;
      p[at] = (unsigned char)(n >> 8);
      p[at + 1] = (unsigned char)n;
      p[at + 2] = (unsigned char)(n >> 8);
      p[at + 3] = (unsigned char)n;
      return 1;
    }
  }
  return 0;
}
