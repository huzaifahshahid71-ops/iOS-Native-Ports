# StarCraft 1.18.8 against the 1.17.0.1 profile

Checked 2026-12-05 on one install: **1.18.8.1891** (June 2017, the build the Battle.net desktop app installed before
Remastered). The question: can Koprulu read it, and what does it hold that 1.17.0.1 does not? The answer in short:

- **The data reads.** It is plain MPQs, not CASC. Every file the simulation reads is byte-equal to the manifest's.
  What differs is audio: 674 of the manifest's 1,126 WAV files (654 speech, all 20 music) were encoded again, with the
  same sizes and the same audio to a few sample steps.
- **Koprulu reads it now** as a data source, and `repack` works: the profile knows the executable, a folder with a
  `.build.info` and no `Data` folder is an MPQ install, and audio of this build is read as `equivalent`
  ([What Koprulu does with it](#what-koprulu-does-with-it)).
- **The executable is a different program**: 8.1 MB, with the Battle.net client inside it and nearly all of its code
  encrypted. Its data tables are the same as 1.17.0.1's; its engine could not be looked at, so 1.18.8 is a data source,
  not a second reference.

The same question for 1.16.1 is [classic-1161.md](classic-1161.md).

## The install

Nine files, 1.18.8's own layout (no `Data` folder):

| file | bytes |
|---|---:|
| `StarCraft.exe` | 8,101,864 |
| `StarDat.mpq` | 66,927,148 |
| `BrooDat.mpq` | 21,786,162 |
| `patch_rt.mpq` | 1,803,889 |
| `Starcraft.mpq` | 606,857,006 |
| `BroodWar.mpq` | 571,847,688 |
| `storm.dll` | 453,608 |
| `.build.info` | 449 |
| `Release Notes.txt` | 37,327 |

`.build.info` is the Battle.net app's: one row, branch `eu`, `Active 1`, CDN path `tpr/sc1live`, tags `Windows EU?
enUS speech?:Windows EU? enUS text?`, version `1.18.8.1891`. It is the same format as Remastered's, which is why detection cannot go
by that file alone. `Release Notes.txt` lists 1.18.0 (windowed mode, observer mode, popular maps, actions per minute, a new
OpenGL backend, a higher turn rate on Battle.net, palette fixes, UPnP, replay autosave, anti-cheat) and then 1.16.1 and
before: there is no 1.17 in it, and nothing for 1.18.1 to 1.18.8.

## The executable

| | 1.18.8.1891 | 1.17.0.1 | 1.16.1 |
|---|---|---|---|
| size | 8,101,864 | 1,243,112 | 1,220,608 |
| SHA-256 | `339d0a5340fe385eaa4d4f7f7e61dba4f62af0d976be4a459d380ccee488f516` | `94dea44898a3934cdfae2a8149c0044db8ad1af4b4bc54306cdca3b1612d6ed0` | `ad6b58b27b8948845ccfa69bcfcc1b10d6aa7a27a371ee3e61453925288c6a46` |
| PE time stamp | 2017-06-09 | 2016-07-08 | 2009-01-08 |
| entry | `0x4c7d80` | `0x4d5198` | `0x404c21` |
| `.text` | 6.4 MB, entropy 7.99 | 0.95 MB, 6.68 | 1.0 MB, 6.76 |
| signed | yes (Authenticode, 6 KB) | no | no |

- **Code is encrypted.** 1,523 of the 1,581 4 KiB blocks of `.text` have entropy above 7.5. The plain ones are islands:
  the TLS callback (`0x403d90`) and the entry point are ordinary x86, so the decryption runs at start. Whatever does it
  was not looked at; nothing of the engine's code can be compared or disassembled from the file. (Remastered's lighting
  note in the README is the same situation.)
- **The imports are hidden** (the directory holds `MessageBoxW` and `ClientSdk.dll` ordinal 1; the rest is resolved at
  run time). `ClientSdk.dll` is not in the folder: the game wants the Battle.net app running.
- **The Battle.net client is linked in.** The RTTI names are `battlenet::`, `ClientSdk::` (`IGameAdvertiseInfoV1`,
  `ILegacyChatEventsV1`, ...), `tact::CASCHandler`, `casc::`, and the strings hold GLSL 120 and 330 shaders. That is the
  growth from 1.2 MB to 8.1 MB. The install has no CASC store: its game files are the MPQs.
- **The data tables are there, whole, in the sections that are not encrypted** (`.rdata`, `.data`). All of what is
  compared in classic-1161.md is byte-equal here:

| table | 1.17.0.1 | 1.16.1 | 1.18.8 |
|---|---|---|---|
| map signature modulus, 256 bytes + exponent | `0x4eec90` | `0x5007d8` | `0xa4fbe0` |
| unit recipes (1,090 bytes) | `0x50da88` | `0x514178` | `0xb0d3a0` |
| cheat hashes (17 of 8 bytes) | `0x4eb97c` | `0x500af8` | `0xa32f88` |
| Zerg campaign table | `0x4f0700` | `0x4ffca0` | `0xa37c70` |
| Terran campaign table | `0x4f0680` | `0x4ffc20` | `0xa37bf0` |
| Protoss campaign table | `0x4f0778` | `0x4ffd18` | `0xa37ce8` |
| `expzerg`, `expterran`, `expprotoss` | `0x4f0848`, `0x4f07f0`, `0x4f08d8` | `0x4ffde8`, `0x4ffd90`, `0x4ffe78` | `0xa37db8`, `0xa37d60`, `0xa37e48` |
| requirement bytecode: orders, research, tech use, upgrades | `0x502090`, `0x501ca0`, `0x501de0`, `0x501958` | `0x514cf8`, `0x514908`, `0x514a48`, `0x5145c0` | `0xb0bf30`, `0xb0bb40`, `0xb0bc80`, `0xb0b7f8` |

Not compared, because they hold addresses of the executable's own code or data: the DAT loader's descriptors, the
button sets, the AI operand table, the iscript header table, the CHK descriptors. In this build the code behind them is
encrypted too.

The map key is where `kp_map_key_from_executable` can read it (a `.rdata` address): the same modulus.

## The archives

Entries compared by their hash-table keys (names are not needed), read through StormLib, against 1.17.0.1's small
archives and the CDs' two:

| archive | 1.18.8 bytes, entries | 1.17.0.1 / CD bytes, entries | equal | differ | only in 1.18.8 | only in 1.17 |
|---|---|---|---:|---:|---:|---:|
| `StarDat.mpq` | 66,927,148, 2,925 | 66,184,580, 2,924 | 2,907 | 16 | 2 | 1 |
| `BrooDat.mpq` | 21,786,162, 931 | 23,847,431, 946 | 929 | 1 | 1 | 16 |
| `patch_rt.mpq` | 1,803,889, 180 | 984,571, 179 | 179 | 0 | 1 | 0 |
| `Starcraft.mpq` | 606,857,006, 890 | 601,389,682, 782 | 730 | 42 | 118 | 10 |
| `BroodWar.mpq` | 571,847,688, 1,252 | 566,279,173, 1,164 | 430 | 733 | 89 | 1 |

Against the profile's manifest (4,409 files, each read by the profile's resolution order):

- **3,735 files are byte-equal to the manifest's.** All of them that Koprulu hashes as inputs of the simulation, and
  everything that is not audio.
- **674 are not**: 654 of the 1,106 speech WAVs and all 20 music WAVs, read from `BroodWar.mpq` and `Starcraft.mpq`. The
  size of each is the same. The archive holds them ADPCM-compressed (MPQ wave compression) with a slightly different
  stored size (`ZAB08ZKE.wav` 28,966 bytes in the CD's, 28,960 in 1.18.8's; the unpacked size 83,486 both); the
  unpacked PCM header is equal and the samples differ: `ZAB08ZKE.wav` 6,511 of 83,442 bytes, the largest sample step 59
  of a peak of 32,700, the mean 1.7; `ComBeep0.wav` the largest step 1. It is the same recording compressed again.
  The other 452 speech WAVs are byte-equal.
- **`pab05ura.wav` is whole** (its manifest bytes; the reference 1.17.0.1 copy is the one damaged in the CD's read,
  [campaigns.md](campaigns.md#damaged-archive-entry)). A repack made from 1.18.8 carries it.

What is only on one side, none of it a manifest name:

- `Starcraft.mpq`, 118 only in 1.18.8: the Mac files (`MacFiles\DF.*`, its help pages and images), installers and
  other archives; 10 only on the CD (5 MPQs, 3 EXEs, a Smacker movie, one unnamed). `BroodWar.mpq`, 89: the same kind (22 JPEGs, 12 EXEs, 2
  MPQs).
- `BrooDat.mpq`, 16 only in 1.17.0.1: Windows files (`battle.snp`, `standard.snp`, `storm.dll`, `StarCraft.exe`,
  `StarEdit.exe`, DLLs, a help file); 1.18.8 keeps them in `StarDat.mpq` only.
- `StarDat.mpq`: 16 entries differ, none a manifest name: 11 of the same size (the encrypted fonts among them,
  `font8.fnt` checked, as in 1.16.1, and three of 72 bytes) and 5 of other sizes (`license.txt`, 12,719 against 10,617
  bytes, is one). Koprulu reads the fonts' plaintext from the CD archive (`files\font`), which 1.18.8 carries.
  `battle.snp`, `standard.snp` and `storm.dll` in 1.18.8's `StarDat.mpq` are byte-equal to 1.17.0.1's; the exe carries a
  Battle.net client of its own, so `battle.snp` is probably unused (not checked).
- The small archives now carry a `(listfile)` (1.17.0.1's do not): the 16 unnamed entries could be named from it.
- `patch_rt.mpq` holds the same 179 entries, byte-equal, in a larger file.

## What Koprulu does with it

- **Detection** (`kp_res_detect`, [kp_res.c](../../native/kp_app/kp_res.c)): a `.build.info` used to make a folder
  Remastered's before anything else, and 1.18.8's has one. Now a `.build.info` with a `Data` folder (the CASC store), or
  with none of the profile's archives, is CASC; a folder that has the profile's executable or its first archive is MPQ.
  Remastered's folder is read as before (it always has `Data`).
- **The build**: `other_builds` of [bw-1.17.0.1.json](../../defs/profile/bw-1.17.0.1.json) holds `1.18.8` (size, SHA-256
  as above, `map_key_va` `0xa4fbe0`) beside 1.16.1's, with a new field, `audio_reencoded`, set for this build only.
  `tools/defs_c.py` carries it into `KpDefsExecutable`.
- **The audio.** The manifest's digests of the WAVs are 1.17.0.1's bytes, and the simulation does not read audio; a
  1.18.8 copy is the same recordings. On an install whose executable is a build with `audio_reencoded`, a WAV that is
  not a simulation input and comes from a campaign-role archive (`Starcraft.mpq`, `BroodWar.mpq`) is read by size and
  reported `equivalent` (the status Remastered's rebuilt files have), not `exact`. Nothing else is relaxed: the
  simulation inputs, every other file and every other archive are still checked by digest. `kp_convert repack` lists
  those files `equivalent` in the repack's listing, and the repack reads them back as such (`equivalent` lines are not
  held to the manifest digest at load, `exact` and `derived` ones are).

What each tool does on the install as it is (`$OLD` is the folder of the nine files above):

| | 1.18.8 |
|---|---|
| `kp_convert verify "$OLD"` | exit 0: `res: StarCraft.exe is the 1.18.8 build: its data is the profile's`; core 3,283 files exact; mission speech 1,106 files equivalent; music 20 files equivalent |
| `kp_convert repack --hd none --locales none` | 4,437 files (3,283 exact, 1,126 equivalent, 28 converted), 67 `koprulu*.mpq`; the 38 that differ from the 1.17.0.1 repack's are the speech and music packs, whose Ogg Vorbis is made from the other WAV bytes (`koprulu-music.mpq` 28,876,860 against 28,876,280 bytes), and `koprulu-protoss-protoss10.mpq`, which has `pab05ura.wav` whole (924,328 against 809,721 bytes) |
| the app, headless, `--mission terran/terran01`, from the install | the same counts as on 1.17.0.1 (4 files missing, 1,351 absent, 3,206 exact/equivalent) and the same screenshot |
| the same, from that repack alone (the install not given) | 4 files missing, 3,206 repacked: the same as from 1.17.0.1's repack, and the same screenshot byte for byte |

Checks in the tree, [tests/c/test_res.c](../../tests/c/test_res.c):

- `res_detect_tells_a_classic_build_info_from_remasters` (synthetic folders): a `.build.info` alone is CASC; with the
  profile's executable or its first archive and no `Data`, MPQ; with a `Data` folder (in any case), CASC again; a *file*
  called `Data` is no store; a repack beats both.
- `res_reads_reencoded_audio_as_equivalent` (synthetic archives): on a build with `audio_reencoded`, a WAV of a
  campaign-role archive with the manifest's size and other bytes reads `equivalent`, a core archive's WAV and a file that
  is not audio read `exact`; on another build the same WAV is `exact`, checked by size; a repack listing may name such a
  file `equivalent`, and an `exact` line with another digest is still refused.
- `defs_executable_finds_the_build` (three builds, only 1.18.8's `audio_reencoded`), `map_key_is_the_same_in_1_18_8`
  and `res_reads_a_1_18_8_install` (a real install: the build is named, the key is found at `0xa4fbe0`, every manifest
  file is read, nothing read as `exact` differs from the manifest's bytes, `equivalent` files are audio only, over a
  thousand of them with other bytes).

The last two need `KP_TEST_ORIGINAL_1188` (a real install; they skip without it), and `tools/ci.sh` has a
`KOPRULU_ORIGINAL_1188` step like 1.16.1's (verify, and the suites with the real folder). The whole C suite with the
three originals: 894 passed.

## What is not known

- **1.18.8's engine against the oracle.** The code is encrypted: it could not be compared, run under the emulator
  (whose hooks are 1.17.0.1's addresses), or disassembled from the file. The 1.18.0 notes name turn rate, palette,
  windowing, observer mode and an OpenGL backend; none of the gameplay tables compared above changed; no mission was run
  on this build. 1.18.8 is a data source, not a second reference.
- **Network.** The 1.18.0 notes name a higher turn rate and LAN fixes, and the exe carries a Battle.net client. Whether
  a 1.18.8 client joins a Koprulu LAN game (or the reverse) was not tried.
- **Replays.** 1.18.0 autosaves replays; the format of one from 1.18.8 was not seen.
- **Other 1.18.x builds** (1.18.0 to 1.18.7, and the ones after 1.18.8): only 1.18.8.1891 was looked at.
- **A 1.18.8 install on another language** than `enUS`.

- **`kp_convert manifest --check` on a 1.18.8 install** was not run (the recorder is 1.17.0.1's).
- **A case-sensitive file system** (Linux): the `Data` folder test goes through the same any-case scan as the file
  lookup; not run there.

Reproduce, with `$OLD` the install's folder as the Battle.net app made it (the `.build.info` stays):

```bash
build/cmake/kp_convert verify "$OLD"
build/cmake/kp_convert repack "$OLD" --out build/repack/old118 --hd none --locales none
KP_TEST_ORIGINAL_1188="$OLD" KP_TEST_ORIGINAL="$SC" build/cmake/kp_test test_res
tools/ci.sh        # with KOPRULU_ORIGINAL_1188="$OLD" in the environment
```
