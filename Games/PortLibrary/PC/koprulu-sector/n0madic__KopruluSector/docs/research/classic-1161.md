# StarCraft 1.16.1 against the 1.17.0.1 profile

Checked 2026-12-05 on a 1.16.1 install (`StarCraft.exe` of 1,220,608 bytes) with the CDs' archives beside it. The
question: what must Koprulu change to read and repack a 1.16.1 install, which it was never built against? The answer
is one thing, the executable: **every file the game reads is the same in both versions**, and the executable's data the
game uses is the same too. The profile knows two builds of `StarCraft.exe` now ([defs/profile/bw-1.17.0.1.json](../../defs/profile/bw-1.17.0.1.json),
`other_builds`).

What this does not show: that 1.16.1's *engine* plays as 1.17.0.1's does. The oracle (the original running in an
emulator, [full-game-emulation.md](full-game-emulation.md)) is 1.17.0.1's executable; none of 1.16.1's was run. See
[What is not known](#what-is-not-known).

## The two executables

| | 1.16.1 | 1.17.0.1 |
|---|---|---|
| size | 1,220,608 | 1,243,112 |
| SHA-256 | `ad6b58b27b8948845ccfa69bcfcc1b10d6aa7a27a371ee3e61453925288c6a46` | `94dea44898a3934cdfae2a8149c0044db8ad1af4b4bc54306cdca3b1612d6ed0` |
| PE time stamp | 2009-01-08 | 2016-07-08 |
| image base, entry | `0x400000`, `0x404c21` | `0x400000`, `0x4d5198` |
| sections | `.text .rdata .data .rsrc` (no relocations) | `.text .rdata .data .rsrc .reloc` |
| compiler (earlier notes: `work/match.py`) | Visual C++ 7.1 | Visual C++ 12 |

Every address moved. What was compared byte for byte (the tables the profile's `defs/` hold, which were read from
1.17.0.1's executable):

- **The unit recipes** (`defs/requirements`): the 1,092 bytes of 0x50da88..0x50deca are in 1.16.1 whole, at 0x514178.
- **The campaign tables** (`defs/campaign`): the rows of Zerg, Terran, Protoss, and the three expansion tables are in
  1.16.1 at 0x4ffca0, 0x4ffc20, 0x4ffd18, 0x4ffde8, 0x4ffd90 and 0x4ffe78, row for row.
- **The cheat hashes**: all 17 of them (the two 32-bit words of each) are in 1.16.1 at 0x500af8..0x500b80.
- **The map signature modulus** (Blizzard's RSA-2048 key, [kp_map_class.h](../../native/kp_app/kp_map_class.h)): the
  same 256 bytes with the exponent word 65537 at +0x100, at **0x5007d8** in 1.16.1 (1.17.0.1: 0x4eec90).
- **The icon**: `kp_convert icon` gives the same pixels from both executables (the 64/48/32/16 images).

Not compared, because they hold addresses of the executable's own code or data and so differ by construction: the DAT
loader's descriptors (`defs/dat`), the button sets (`defs/ui`), the AI dispatcher's operand table (`defs/ai`), the
iscript header table, the CHK loader's descriptors. Their *meaning* in 1.16.1 was not established. The earlier
cross-version work (`work/match.py`, 619 functions of 1.16.1 matched to 1.17.0.1's) is where a check would start.

## The archives

`kp_convert`'s manifest has 4,409 files. All of those the three small archives hold are **byte-equal** in 1.16.1 (every
entry of both versions was compared by its hash-table key, not by name, and read through StormLib):

| archive | 1.16.1 | 1.17.0.1 | entries equal | only in 1.16.1 | only in 1.17.0.1 | differ |
|---|---:|---:|---:|---:|---:|---:|
| `StarDat.mpq` | 66,184,491 bytes, 2,912 entries | 66,184,580 bytes, 2,924 | 2,901 | 0 | 12 | 11 |
| `BrooDat.mpq` | 21,502,233 bytes, 903 | 23,847,431 bytes, 946 | 895 | 0 | 43 | 8 |
| `Patch_rt.mpq` | 585,404 bytes, 70 | 984,571 bytes, 179 | 59 | 10 | 119 | 1 |

None of the differing or one-sided entries is a name of the manifest:

- StarDat, only in 1.17.0.1: 12 files, by their sizes Windows files (`Local.dll`, `EditLocal.dll`, `Riched20.dll`,
  `Smackw32.dll`, `InstCC.exe`, others) that a 1.16.1 folder keeps loose or lacks. The 11 that differ have the same
  sizes and other bytes: eight of them are the game's own encrypted fonts (the five sizes of
  [native-font-decoder.md](native-font-decoder.md) among them) and three are 72 bytes. Koprulu reads none of them: it
  takes the fonts' plaintext from the CDs' `BroodWar.mpq` (`files\font`). Whether they decode to the same fonts was not
  tried (the cipher is the original's own).
- BrooDat, only in 1.17.0.1: the deDE, esES, frFR, itIT and ptBR (locales 1031, 1034, 1036, 1040, 1046) `rez\gluAll.tbl`
  and `rez\stat_txt.tbl`, templates and DLLs. The 8 that differ are seven unreadable 2-byte entries (also in 1.17.0.1's
  StarDat) and the locale 1046 `(listfile)`.
- Patch_rt, only in 1.17.0.1: mostly the five locales' copies of the Battle.net and lobby menus (`gluCmpgn`, `gluCustm`,
  `gluScore`, `gluConn`, `gluChat`, `gluAll.tbl`, `stat_txt.tbl`, `network.tbl`, `savegame.bin`, `crdt_exp.txt`, the game
  templates and others). Only in 1.16.1: `rez\statport.bin` (not in the manifest), seven 97-byte files (templates), one of
  1,503 bytes and the listing. The one that differs is the gateways text.

So the simulation's inputs, and everything else the game reads, are the 1.17.0.1 manifest's bytes when read from a
1.16.1 install. `StarCraft.mpq` and `BroodWar.mpq` of the CDs are the 1998 archives for both; patching does not change
them.

### Install folders that do not read

- A CD-less 1.16.1 folder (the shape a copy for bots comes in): its `StarCraft.mpq` has 104 entries and 57 MB against
  the CD's 782 and 601 MB: 53 entries equal, 20 differ (19 music tracks, many at half the CD's size, `title.wav` 6.3 MB
  against 12.5 MB, and `rez\gluLoad.bin`), 31 the CD's does not have (glue palettes, `RadioFreeZerg.wav`), no campaigns,
  no speech, no `files\font`. It has no `BroodWar.mpq`. Koprulu stops at `files\font\font8.fnt: not in the data` (61
  files missing). The fonts are in that folder only encrypted, and decoding them is not implemented (the original's
  own routines derive the key, see native-font-decoder.md): **put the CDs' two archives beside it**, the way a real
  install is made.
- A 1.18.x install (the 2017 Battle.net app's, before Remastered) is a different case: plain MPQs and an 8.1 MB
  `StarCraft.exe`, with a `.build.info` but no `Data` folder. It reads (1.18.8 is the build seen), apart from 674 WAVs
  encoded again, which read as `equivalent`; see [classic-118.md](classic-118.md).

## What the profile does now

- `defs/profile/bw-1.17.0.1.json`: `executable` (the profile's own build: version, size, SHA-256, `map_key_va`) and
  `other_builds` (1.16.1's). `tools/defs_c.py` writes them as `KpDefsExecutable` of `kp_defs.h`; the profile's own
  build is the first.
- `kp_defs_executable` finds a build by size and digest. `kp_res_executable` returns the bytes and the build, and
  `kp_data_map_key` reads the key at that build's address. The icon and `verify` accept either build.
- `kp_res_open` says in the log when an install's executable is not the profile's own build: `res: StarCraft.exe is the
  1.16.1 build: its data is the profile's` (the same file as before reports `res: 1.17 install DIR`: the source's kind
  is still "classic", the data being the same).
- A repack made from a 1.16.1 install **is the same bytes** as 1.17.0.1's: all 67 `koprulu*.mpq` files of
  `repack --hd none --locales none` compared equal with `cmp`, the core one 49,588,345 bytes. A repack does not
  carry the version, and needs no change. (The map key is not in a repack: with it, as before, every map's class is 0.)

## Checks made

On 1.16.1's `StarCraft.exe`, `StarDat.mpq`, `BrooDat.mpq`, `patch_rt.mpq` and DLLs with the CDs' archives of a 1.17.0.1
install beside them (links in a folder; the maps from the same install):

- `kp_convert verify`: exit 0, 3,283 core files exact, 1,105 of 1,106 speech files exact (the 1.17.0.1 install's own
  damaged copy `pab05ura.wav`, the same one), 20 music files exact.
- `kp_convert icon`: the same pixels as from 1.17.0.1.
- `kp_convert repack`: the same bytes (above).
- The app, headless, `--mission terran/terran01`: the same counts as on the 1.17.0.1 install (4 files missing, 1,351
  absent, 3,206 exact) from the install and from its repack.
- `kp_test` (`KP_TEST_ORIGINAL_1161`, `KP_TEST_ORIGINAL`): the executable is recognised as the 1.16.1 build, its
  key is found at 0x5007d8 and is the same modulus as 1.17.0.1's, the manifest files read exact.

Reproduce, with a folder named by `$OLD` that holds a 1.16.1 `StarCraft.exe`, its `StarDat.mpq`, `BrooDat.mpq` and
`patch_rt.mpq`, and the CDs' `StarCraft.mpq` and `BroodWar.mpq`:

```bash
build/cmake/kp_convert verify "$OLD"
KP_TEST_ORIGINAL_1161="$OLD" KP_TEST_ORIGINAL="$SC" build/cmake/kp_test test_res
tools/ci.sh        # with KOPRULU_ORIGINAL_1161="$OLD" in the environment: a verify step and the tests above
```

## What is not known

- **1.16.1's engine against the oracle.** Koprulu's simulation was compared with 1.17.0.1's executable. The 1.17.0.1
  patch's notes name only network turn rate, palette, Battle.net text and save-migration changes, and every
  gameplay table compared above is equal, but no mission was run on 1.16.1's executable, and a replay of a real
  1.16.1 game was not played back. The emulator's hooks hold 371 distinct 1.17.0.1 addresses: running 1.16.1 under it
  is a port of them, not a flag. Until then 1.16.1 is a data source, not a second reference.
- The tables not compared above (DAT descriptors, buttons, AI operands, iscript header, CHK descriptors).
- 1.16.1 on a localized (non-English) install, and Remastered's `Local.dll`-less layout: not seen.
- Network play with a 1.16.1 client: the lobby's version bytes were not looked at.
