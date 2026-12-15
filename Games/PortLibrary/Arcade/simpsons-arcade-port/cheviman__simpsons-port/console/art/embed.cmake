# Name:        embed.cmake
# Description: the ChevimanPorts splash (chevimanports.bmp, Sebas's own) as a C array, to build into the games that
#              have no file beside them
# Version:     0.1.0
# Created:     12-12-2026
# Modified:    12-12-2026
# Author:      Sebastian Toyos
#
# Usage: cmake -DPICTURE=chevimanports.bmp -DOUT=splash_picture.c -P embed.cmake
# The array is the .bmp as it is: main.c reads it with SDL and hands its pixels to the console (splash_from_executable,
# SIMPSONS_SPLASH_EMBEDDED). Bytes, not a string: MSVC takes no string literal longer than 64 KB. As
# ports/sdl2/prompts/embed.cmake.

file(READ "${PICTURE}" hex HEX)
string(LENGTH "${hex}" digits)
math(EXPR size "${digits} / 2")
string(REPEAT "[0-9a-f]" 48 row)    # (24 bytes a row: CMake's expressions have no {n})
string(REGEX REPLACE "(${row})" "\\1\n" hex "${hex}")
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
string(REPLACE "\n" "\n\t" bytes "${bytes}")
file(WRITE "${OUT}" "/* The ChevimanPorts splash (console/art/chevimanports.bmp), written by console/art/embed.cmake: the .bmp's
   ${size} bytes */
#include <stddef.h>

const unsigned char simpsons_splash_bmp[] = {
\t${bytes}
};
const size_t simpsons_splash_bmp_size = ${size};
")
