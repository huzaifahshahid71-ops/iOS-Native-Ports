/**
 *    Name:        assets_internal.h
 *    Description: what the game's load and pack (assets_pack.c) share with its check (ports/headless/assets_check.c):
 *                 the game as the shared module (tools/core/runtime/assets/apack.h) knows it, and the state of its
 *                 last load
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef ASSETS_INTERNAL_H
#define ASSETS_INTERNAL_H

#include "game/assets.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const apack_game game_assets_game;
extern apack_load game_assets_state;

#ifdef __cplusplus
}
#endif

#endif
