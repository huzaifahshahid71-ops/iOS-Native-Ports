# PortLibrary full audit — 2026-12-15

Source: <https://portlibrary.com/library/>. Machine-readable data: [`catalog/ports.json`](../catalog/ports.json) (`portlibrary_audit` and `upstream_repositories`).

> **Nothing in this audit was built or run on an iOS device.** Every device, performance, minimum-iOS and compatibility statement below is a developer or PortLibrary claim unless it is labelled as repository evidence (read from the upstream repository's own files). `independently_verified` is `false` for every entry.

## Summary

- Website listings: **205**; listed versions/variants: **227**.
- Versions with a linked source repository: **225**; without one: **2**.
- Distinct upstream repositories inspected: **208** (all reachable: True).
- Classification of versions: static-recompilation 85, decompilation 51, engine-reimplementation 37, native-ios-port 26, compatibility-runtime 19, experimental-proof-of-concept 9.
- Build status of linked repositories (by version): src + iOS build + macOS CI 99, src + iOS build files 90, overlay/scripts over upstream 13, src, no iOS build files found 10, no buildable source 5, prebuilt IPAs only 4, CI builder for upstream 3, patch only 1.
- Integration decision for every entry: **link-only**. No submodules were added (see [Integration decision](#integration-decision)).

## Classification key

| Value | Meaning in this audit |
|---|---|
| native-ios-port | Existing open-source engine/game source compiled for iOS (source port). |
| static-recompilation | Original console/PC machine code translated ahead of time to C/C++ (XenonRecomp, ReXGlue, N64Recomp, PS2Recomp, ps3recomp, xboxrecomp …). |
| decompilation | Game rebuilt from a matching or functional decompilation (e.g. HarbourMasters ports, OpenGOAL, zeldaret). |
| engine-reimplementation | Clean-room or reverse-engineered replacement engine using user-supplied data (OpenMW, VCMI, ScummVM …). |
| compatibility-runtime | Runs original binaries/data through a runtime layer: NXNative-style Switch runtimes, FEXCore/shadPS4, embedded emulator cores (MAME, PCSX ReARMed, Flycast, LakeSnes), GameMaker runner. |
| experimental-proof-of-concept | Self-described proof of concept, or the linked repository has no buildable source (README-only or IPA-only). |

Classification follows the technique described on PortLibrary and in the upstream README; it was not established by reading the code.

## Complete inventory

Min iOS: **claim** = PortLibrary/developer statement; **build** = deployment target found in the repository's build files. License = text of the repository's top-level license file (code only, never the game). Where several build-file targets are listed, all distinct values found are shown; some may belong to bundled dependencies.

| # | Game | Plat. | Version / project | Developer | Upstream repository | Class | License (detected) | Build status | Min iOS claim / build |
|---|---|---|---|---|---|---|---|---|---|
| 1 | [Alone in the Dark](https://portlibrary.com/port/aitd-ios/) | PC | aitd | xesf | [xesf/aitd](https://github.com/xesf/aitd) | engine-reimplementation | GPL-3.0 | src + iOS build + macOS CI | — / 15.0 |
| 2 | [Animal Crossing](https://portlibrary.com/port/nookery/) | GC | Nookery | flyngmt | [flyngmt/Nookery](https://github.com/flyngmt/Nookery) | decompilation | CC0-1.0 | src + iOS build files | — / — |
| 3 | [Animal Crossing: New Horizons](https://portlibrary.com/port/animal-crossing-new-horizons/) | NSW | ACNH Mobile | huajiaoshu520 | [huajiaoshu520/acnh-mobile](https://github.com/huajiaoshu520/acnh-mobile) | compatibility-runtime | MIT | src + iOS build + macOS CI | 26 / — |
| 4 | [Another Crab's Treasure](https://portlibrary.com/port/another-crabs-treasure/) | NSW | Another Crab's Treasure for iOS (NXNative) | NX2Apple (LNPANDY) | [LNPANDY/NX2Apple](https://github.com/LNPANDY/NX2Apple) | compatibility-runtime | MIT | src + iOS build + macOS CI ⚠ | 26 / 26.0 |
| 5 | [Apotris](https://portlibrary.com/port/apotris-ios/) | GBA | Apotris iOS | rebelancap | [rebelancap/apotris-ios](https://github.com/rebelancap/apotris-ios) | native-ios-port | AGPL-3.0 | src + iOS build files | 17 / 17.0 |
| 6 | [Assassin's Creed II](https://portlibrary.com/port/ac2-ios/) | — | Assassin's Creed II iOS Port | Ke619 | [Ke619/LamaCelata2-iOS](https://github.com/Ke619/LamaCelata2-iOS) | static-recompilation | GPL-2.0 | src + iOS build + macOS CI | 17 / 17.0 |
| 7 | [Banjo-Kazooie](https://portlibrary.com/port/lighthouse-ios/) | N64 | Lighthouse iOS | rebelancap | [rebelancap/Lighthouse-ios](https://github.com/rebelancap/Lighthouse-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 8 | [Battlefield 3](https://portlibrary.com/port/bf3-pocket/) | 360 | BF3 Pocket | LoveRecompWithAI | [LoveRecompWithAI/bf3-pocket](https://github.com/LoveRecompWithAI/bf3-pocket) | static-recompilation | GPL-3.0 | src + iOS build files | 17 / — |
| 9 | [Berserk: Millennium Falcon Hen Seima Senki no Sho](https://portlibrary.com/port/berserk-ios/) | PS2 | Berserk for iOS | DevZer0D4Y | [DevZer0D4Y/Berserk-iOS](https://github.com/DevZer0D4Y/Berserk-iOS) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 10 | [Black (PS2 Edition)](https://portlibrary.com/port/black-ps2-ios/) | PS2 | Black (PS2) | iSolution (royilkom-alt) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 17 / — |
| 11 | [Black (Xbox Edition)](https://portlibrary.com/port/black-xbox-ios/) | XBOX | Black (Xbox) | jimbon25 | [jimbon25/Black-iOS](https://github.com/jimbon25/Black-iOS) | static-recompilation | MIT | src + iOS build + macOS CI | — / 15.0 |
| 12 | [Black & White](https://portlibrary.com/port/openblack/) | PC | openblack | openblack team | [openblack/openblack](https://github.com/openblack/openblack) | engine-reimplementation | GPL-3.0 | src + iOS build files | — / — |
| 13 | [Blood](https://portlibrary.com/port/notblood-chosen/) | PC | NotBlood Chosen | AdrianPol-projects | [AdrianPol-projects/NotBlood-Chosen](https://github.com/AdrianPol-projects/NotBlood-Chosen) | native-ios-port | none-found | src + iOS build + macOS CI | — / 11.0, 15.0 |
| 14 | [Bloodborne](https://portlibrary.com/port/bloodborne-ios/) | PS4 | bloodborne-ios (PoC) | nekodesusan-prog | [nekodesusan-prog/bloodborne-ios](https://github.com/nekodesusan-prog/bloodborne-ios) | experimental-proof-of-concept | GPL-2.0 | src + iOS build + macOS CI | — / 18.0 |
| 15 | [Bust a Groove](https://portlibrary.com/port/opengroove/) | PS1 | OpenGroove | Keyaku | [Keyaku/OpenGroove](https://github.com/Keyaku/OpenGroove) | decompilation | GPL-3.0 | src + iOS build files | — / — |
| 16 | [Caesar III](https://portlibrary.com/port/caesarpad/) | PC | CaesarPad | chrissotraidis | [chrissotraidis/caesarpad](https://github.com/chrissotraidis/caesarpad) | engine-reimplementation | AGPL-3.0 | src + iOS build + macOS CI | 15 / 15.0 |
| 17 | [Call of Duty 4: Modern Warfare](https://portlibrary.com/port/recod4/) | PC | ReCoD4 | DevZer0D4Y | [DevZer0D4Y/ReCoD4](https://github.com/DevZer0D4Y/ReCoD4) | native-ios-port | GPL-3.0 | src + iOS build files | 17 / 10.0, 10.13, 11.0 |
| 18 | [Call of Duty: Black Ops III](https://portlibrary.com/port/bo3-recomp/) | 360 | BO3 Recomp | arieco57 | [arieco57/bo3-recomp](https://github.com/arieco57/bo3-recomp) | static-recompilation | none-found | src + iOS build + macOS CI | — / 16.0 |
| 19 | [Castlevania: Harmony of Despair](https://portlibrary.com/port/castlevania-harmony-of-despair/) | 360 | HarmonyRecomp for iOS | Dojutsu | [Dojutsu/Harmony-of-Despair](https://github.com/Dojutsu/Harmony-of-Despair) | static-recompilation | none-found | src, no iOS build files found | — / — |
| 20 | [Chaos Rings](https://portlibrary.com/port/chaos-rings-ios/) | VITA | CR1:U | DuIslingr | [DuIslingr/CR1-U](https://github.com/DuIslingr/CR1-U) | engine-reimplementation | GPL-2.0 | src + iOS build + macOS CI | 15 / 11.0, 15.0 |
| 21 | [Chaos Rings II](https://portlibrary.com/port/chaos-rings-2-ios/) | VITA | CR2-U | DuIslingr | [DuIslingr/CR2-U](https://github.com/DuIslingr/CR2-U) | engine-reimplementation | GPL-2.0 | src + iOS build + macOS CI | 15 / 11.0, 15.0 |
| 22 | [Chaos Rings III](https://portlibrary.com/port/chaos-rings-3-ios/) | VITA | CR3-U | DuIslingr | [DuIslingr/CR3-U](https://github.com/DuIslingr/CR3-U) | engine-reimplementation | GPL-2.0 | src + iOS build + macOS CI | 15 / 11.0, 15.0 |
| 23 | [Chaos Rings Omega](https://portlibrary.com/port/chaos-rings-omega-ios/) | VITA | CRO-U | DuIslingr | [DuIslingr/CRO-U](https://github.com/DuIslingr/CRO-U) | engine-reimplementation | GPL-2.0 | src + iOS build + macOS CI | 15 / 11.0, 15.0 |
| 24 | [Command & Conquer: Red Alert](https://portlibrary.com/port/ratouch/) | PC | RAtouch | chrissotraidis | [chrissotraidis/ratouch](https://github.com/chrissotraidis/ratouch) | native-ios-port | GPL-3.0 | src + iOS build + macOS CI | 15 / — |
| 25 | [Crash Team Racing](https://portlibrary.com/port/ctrpad/) | PS1 | CTRPad | chrissotraidis | [chrissotraidis/ctrpad](https://github.com/chrissotraidis/ctrpad) | decompilation | GPL-3.0 | src + iOS build + macOS CI | 15 / 11.0 |
| 26 | [Dante's Inferno](https://portlibrary.com/port/dante-inferno/) | 360 | Hell's Gate iOS R10/R9 | PortLibrary | [PortLibrary/hells-gate-ios](https://github.com/PortLibrary/hells-gate-ios) | static-recompilation | none-found | src, no iOS build files found | 27 (as stated on page) / — |
| 27 | [Def Jam: Fight for NY](https://portlibrary.com/port/def-jam-ffny-ios/) | XBOX | Def Jam FFNY iOS Native Port | Wahadinho | [Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port](https://github.com/Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port) | static-recompilation | MIT | src + iOS build files | — / — |
| 28 | [Devil May Cry 4](https://portlibrary.com/port/dmc4-ios/) | 360 | Devil May Cry 4 iOS | trishatiqui1224-ai | [trishatiqui1224-ai/dmc4-ios](https://github.com/trishatiqui1224-ai/dmc4-ios) | static-recompilation | none-found | src + iOS build + macOS CI ⚠ | 16 / 16.0 |
| 29 | [Diablo](https://portlibrary.com/port/devilutionx/) | PC | DevilutionX | Diasurgical | [diasurgical/devilutionX](https://github.com/diasurgical/devilutionX) | decompilation | Sustainable-Use-License | src + iOS build + macOS CI | — / 13.3, 16.3 |
| 30 | [Diablo II: Resurrected](https://portlibrary.com/port/d2r-mobile/) | NSW | D2R Mobile | d2r-mobile | [d2r-mobile/d2r-mobile](https://github.com/d2r-mobile/d2r-mobile) | static-recompilation | MIT | src + iOS build files | 26 (18 shell for 18-25) / 26.0 |
| 31 | [Digger HD](https://portlibrary.com/port/digger-hd-ios/) | PS3 | Digger HD Recompiled | Awis13 | [Awis13/digger-hd-recomp](https://github.com/Awis13/digger-hd-recomp) | static-recompilation | MIT | src + iOS build files | 17 / 14.0, 17.0 |
| 32 | [Donkey Kong Country](https://portlibrary.com/port/dkc1recomp/) | SNES | DKC1Recomp | Elliott Tate | [elliotttate/DKC1Recomp](https://github.com/elliotttate/DKC1Recomp) | static-recompilation | MIT | src + iOS build files | — / — |
| 33 | [Doom & Doom II](https://portlibrary.com/port/uzdoom-ios/) | PC | UZDoom for iOS | sithewok13-dev | [sithewok13-dev/UZDoom](https://github.com/sithewok13-dev/UZDoom) | native-ios-port | GPL-3.0 | src + iOS build + macOS CI | 15 / 10.13, 11.0, 12.0 |
| 34 | [Doom & Doom II](https://portlibrary.com/port/uzdoom-ios/) | PC | GZDoom iOS | yoshisuga | [yoshisuga/gzdoom](https://github.com/yoshisuga/gzdoom) | native-ios-port | GPL-3.0 | src + iOS build files | 15 / 10.13, 15.0 |
| 35 | [Doom 3](https://portlibrary.com/port/doom3-ios/) | PC | DOOM 3 for iPhone | sithewok13-dev | [sithewok13-dev/doom3-ios](https://github.com/sithewok13-dev/doom3-ios) | native-ios-port | none-found | src + iOS build + macOS CI | 18 / 12.0 |
| 36 | [Downhill Domination](https://portlibrary.com/port/downhill-domination-ps2-ios/) | PS2 | Downhill Domination (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 37 | [Downhill Domination](https://portlibrary.com/port/downhill-domination-ps2-ios/) | PS2 | Downhill Revived | skuza-oss | [skuza-oss/downhill-revived](https://github.com/skuza-oss/downhill-revived) | decompilation | GPL-3.0 | src + iOS build files | 18 / — |
| 38 | [Downhill Domination](https://portlibrary.com/port/downhill-domination-ps2-ios/) | PS2 | Downhill Revived iOS | ribeirogustav | [ribeirogustav/downhill-revived-ios](https://github.com/ribeirogustav/downhill-revived-ios) | decompilation | GPL-3.0 | src + iOS build files | 18 / — |
| 39 | [Dragon Ball Z: Budokai Tenkaichi 3](https://portlibrary.com/port/dragon-ball-z-budokai-tenkaichi-3-ps2-ios/) | PS2 | DBZ BT3 (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 17 / — |
| 40 | [Dragon's Dogma: Dark Arisen](https://portlibrary.com/port/dragons-dogma-dark-arisen/) | NSW | Dragon's Dogma DA for iOS | yikalchev | [yikalchev/dragon-dogma-ios-port](https://github.com/yikalchev/dragon-dogma-ios-port) | experimental-proof-of-concept | none-found | no buildable source | 26 / — |
| 41 | [Duke Nukem 3D](https://portlibrary.com/port/raze-ios/) | PC | Raze for iOS | sithewok13-dev | [sithewok13-dev/Raze-iOS-](https://github.com/sithewok13-dev/Raze-iOS-) | native-ios-port | none-found | src + iOS build + macOS CI | 15 / 10.13 |
| 42 | [Duke Nukem 3D](https://portlibrary.com/port/raze-ios/) | PC | eDukeiOS | arjunkl | [arjunkl/eDukeiOS](https://github.com/arjunkl/eDukeiOS) | native-ios-port | none-found | src + iOS build + macOS CI | 15 / 15.0 |
| 43 | [Dune 2000](https://portlibrary.com/port/opend2k/) | PC | OpenD2K | OpenD2K team | [OpenD2K/opend2k](https://github.com/OpenD2K/opend2k) | engine-reimplementation | CC-BY-NC, GPL-3.0, unrecognised-text | src + iOS build + macOS CI | — / — |
| 44 | [EarthBound](https://portlibrary.com/port/earthbound-duo/) | SNES | EarthBound Duo | shelbyklein | [shelbyklein/earthbound-duo](https://github.com/shelbyklein/earthbound-duo) | compatibility-runtime | MIT | src + iOS build files | — / — |
| 45 | [Factorio](https://portlibrary.com/port/pocketorio/) | PC | Pocketorio | Salzanoo | [Salzanoo/Pocketorio](https://github.com/Salzanoo/Pocketorio) | compatibility-runtime | MIT | src + iOS build files | 27 (guide label) / 26.0 |
| 46 | [Fallout](https://portlibrary.com/port/fallout-ce/) | PC | Fallout CE | Alexander Batalov | [alexbatalov/fallout1-ce](https://github.com/alexbatalov/fallout1-ce) | decompilation | Sustainable-Use-License | src + iOS build + macOS CI | — / 10.13, 12 |
| 47 | [Fallout 2](https://portlibrary.com/port/fallout2-ce/) | PC | Fallout 2 CE | Alexander Batalov | [alexbatalov/fallout2-ce](https://github.com/alexbatalov/fallout2-ce) | decompilation | Sustainable-Use-License | src + iOS build + macOS CI | 15 / 10.13, 12 |
| 48 | [Fallout 2](https://portlibrary.com/port/fallout2-ce/) | PC | VaultPad | chrissotraidis | [chrissotraidis/vaultpad](https://github.com/chrissotraidis/vaultpad) | native-ios-port | Sustainable-Use-License | src + iOS build + macOS CI | iPadOS 15 / — |
| 49 | [Fight Night Champion](https://portlibrary.com/port/fight-night-champion-ios/) | 360 | FNC Reborn iOS | trishatiqui1224-ai | [trishatiqui1224-ai/fnc-ios](https://github.com/trishatiqui1224-ai/fnc-ios) | static-recompilation | Apache-2.0 | src + iOS build files | — / 16.3 |
| 50 | [Final Fantasy X](https://portlibrary.com/port/final-fantasy-x-ps2-ios/) | PS2 | FFX (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 51 | [Final Fantasy XI](https://portlibrary.com/port/xi-on-anything/) | PC | XI on Anything | ff-on-anything | [ff-on-anything/xi-on-anything](https://github.com/ff-on-anything/xi-on-anything) | static-recompilation | MIT | src + iOS build + macOS CI | 17 / 17.0 |
| 52 | [Final Fantasy XIII](https://portlibrary.com/port/whiterecomp-ios/) | PC | WhiteRecomp iOS | jguardi001001 | [jguardi001001/WhiteRecomp_ios](https://github.com/jguardi001001/WhiteRecomp_ios) | static-recompilation | none-found | src + iOS build + macOS CI | 17 / — |
| 53 | [Forza Horizon](https://portlibrary.com/port/forza-horizon-ios/) | 360 | Forza Horizon Native iOS Port | Wahadinho | [Wahadinho/Forza-Horizon-x360-Native-iOS-Port](https://github.com/Wahadinho/Forza-Horizon-x360-Native-iOS-Port) | static-recompilation | BSD-3-Clause | src, no iOS build files found | 16 / — |
| 54 | [Forza Horizon 2](https://portlibrary.com/port/forza-horizon-2/) | 360 | Forza Horizon 2 iOS Alpha 1 | PortLibrary | [PortLibrary/forza-horizon-2-ios](https://github.com/PortLibrary/forza-horizon-2-ios) | static-recompilation | none-found | patch only | 26 / — |
| 55 | [Friday Night Funkin'](https://portlibrary.com/port/funkin-ios/) | PC | FunkiniOS | hadobedo | [hadobedo/FunkiniOS](https://github.com/hadobedo/FunkiniOS) | native-ios-port | Apache-2.0 | src, no iOS build files found | — / — |
| 56 | [God of War](https://portlibrary.com/port/god-of-war-ios/) | PS2 | God of War (PS2) iOS Port | ansinerd | [ansinerd/GodOfWar-iOS](https://github.com/ansinerd/GodOfWar-iOS) | static-recompilation | unrecognised-text | overlay/scripts over upstream | 15 / — |
| 57 | [God of War III Remastered](https://portlibrary.com/port/god-of-war-3-ios/) | PS4 | Olympus (gow3-ios) | MohinShaikh5689 | [MohinShaikh5689/god-of-war-3-ios](https://github.com/MohinShaikh5689/god-of-war-3-ios) | compatibility-runtime | GPL-3.0 | src + iOS build + macOS CI | 26 (27 for in-app JIT pairing) / — |
| 58 | [GoldenEye 007 (N64 Edition)](https://portlibrary.com/port/project-midas-ios/) | N64 | Project Midas iOS | rebelancap | [rebelancap/Project-Midas-ios](https://github.com/rebelancap/Project-Midas-ios) | decompilation | MIT | src + iOS build files | — / 15.0 |
| 59 | [GoldenEye 007 (Xbox 360 Edition)](https://portlibrary.com/port/goldeneye-xbla-recomp-ios/) | 360 | GoldenEye 007 XBLA Recompiled | rebelancap | [rebelancap/GoldenEye-Recomp-ios](https://github.com/rebelancap/GoldenEye-Recomp-ios) | static-recompilation | Unlicense | overlay/scripts over upstream | 16 / — |
| 60 | [Gran Turismo 3: A-Spec](https://portlibrary.com/port/gt3-revisited/) | PS2 | GT3 Revisited | Matt Pulsipher | [matt-pulsipher/GT3-revisited](https://github.com/matt-pulsipher/GT3-revisited) | decompilation | MIT | src + iOS build files | 16 / 12.0, 16.0 |
| 61 | [Gran Turismo 4](https://portlibrary.com/port/gt4-revisited/) | PS2 | GT4 Revisited | Matt Pulsipher | [matt-pulsipher/GT4-revisited](https://github.com/matt-pulsipher/GT4-revisited) | decompilation | MIT | src + iOS build + macOS CI | 16 / 12.0, 16.0 |
| 62 | [Grand Theft Auto 2](https://portlibrary.com/port/theftpad/) | PC | TheftPad | chrissotraidis | [chrissotraidis/theftpad](https://github.com/chrissotraidis/theftpad) | decompilation | AGPL-3.0 | src + iOS build files | 16 / — |
| 63 | [Grand Theft Auto IV](https://portlibrary.com/port/theft4/) | 360 | Theft4 | KoreanSeats1 | [KoreanSeats1/Theft4](https://github.com/KoreanSeats1/Theft4) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | — / 16.0 |
| 64 | [Grand Theft Auto IV](https://portlibrary.com/port/theft4/) | 360 | iTheft Auto | Wahadinho | [Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS](https://github.com/Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS) | static-recompilation | GPL-3.0, MIT | src + iOS build files | — / 17.0 |
| 65 | [Grand Theft Auto V](https://portlibrary.com/port/gtav-recomp/) | 360 | GTA V Recompiled | andrewnakas | [andrewnakas/gtav-recomp](https://github.com/andrewnakas/gtav-recomp) | static-recompilation | GPL-3.0 | src + iOS build files | 27 (guide) / — |
| 66 | [Guitar Hero Encore: Rocks the '80s](https://portlibrary.com/port/guitar-hero-encore-rocks-the-80s-ps2-ios/) | PS2 | GH Encore 80s (iSolution) | iSolution | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | none-found | prebuilt IPAs only ⚠ | 18 / — |
| 67 | [Guitar Hero II](https://portlibrary.com/port/guitar-hero-ii-ps2-ios/) | PS2 | Guitar Hero II (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 68 | [Half-Life](https://portlibrary.com/port/xash3d-ios/) | PC | Xash3D for iPhone | sithewok13-dev | [sithewok13-dev/xash3d-fwgs](https://github.com/sithewok13-dev/xash3d-fwgs) | engine-reimplementation | none-found | src + iOS build + macOS CI | 12 / — |
| 69 | [Halo 3](https://portlibrary.com/port/halo-3-ios/) | 360 | Halo 3 iOS Port | IGVartolu | [IGVartolu/halo3-ios-port-beta](https://github.com/IGVartolu/halo3-ios-port-beta) | experimental-proof-of-concept | none-found | prebuilt IPAs only ⚠ | 17 / — |
| 70 | [Halo 3](https://portlibrary.com/port/halo-3-ios/) | 360 | Halo 3 Recomp | DevZer0D4Y | [DevZer0D4Y/Halo3-iOS](https://github.com/DevZer0D4Y/Halo3-iOS) | static-recompilation | MIT | src + iOS build files | 17 / 17.0 |
| 71 | [Halo: Combat Evolved](https://portlibrary.com/port/halo-ce-ios/) | XBOX | Halo CE iOS | SnailBBQ | [SnailBBQ/Halo-CE-IOS](https://github.com/SnailBBQ/Halo-CE-IOS) | native-ios-port | AGPL-3.0 | src + iOS build + macOS CI | 16 / 15.0 |
| 72 | [Halo: Combat Evolved](https://portlibrary.com/port/halo-ce-ios/) | XBOX | Halo CE for iPhone and iPad | NicholasDominici | [NicholasDominici/halo-ce-ios](https://github.com/NicholasDominici/halo-ce-ios) | decompilation | AGPL-3.0 | src + iOS build + macOS CI | 16 / — |
| 73 | [Halo: Combat Evolved](https://portlibrary.com/port/halo-ce-ios/) | XBOX | ChupathingyCE iOS | JizzyRivers | [JizzyRivers/chupathingyce-ios](https://github.com/JizzyRivers/chupathingyce-ios) | decompilation | GPL-3.0 | src + iOS build + macOS CI | 16 / — |
| 74 | [Heroes of Might and Magic III](https://portlibrary.com/port/vcmi/) | PC | VCMI | VCMI team | [vcmi/vcmi](https://github.com/vcmi/vcmi) | engine-reimplementation | GPL-2.0 | src + iOS build files | — / 10.15, 13.0 |
| 75 | [Heroes of Might and Magic IV](https://portlibrary.com/port/rehomm4/) | PC | ReHoMM4 | evilHazzarD | [evilHazzarD/ReHoMM4](https://github.com/evilHazzarD/ReHoMM4) | decompilation | MIT | src + iOS build + macOS CI | — / — |
| 76 | [Heroes of Might and Magic V](https://portlibrary.com/port/hommare/) | PC | HommaRe | livmaster-dev | [livmaster-dev/HommaRe-public](https://github.com/livmaster-dev/HommaRe-public) | static-recompilation | MIT | src + iOS build files | — / 14.0 |
| 77 | [Hitman: Blood Money](https://portlibrary.com/port/hitman-blood-money-ios/) | PC | Open Blood Money | RobiasTheTieper | [RobiasTheTieper/open-blood-money](https://github.com/RobiasTheTieper/open-blood-money) | decompilation | MIT, unrecognised-text | src + iOS build + macOS CI | 16 / — |
| 78 | [Hollow Knight: Silksong](https://portlibrary.com/port/silksong-ios/) | NSW | Silksong Launcher | veave | **none linked** | compatibility-runtime | n/a | no source | — / — |
| 79 | [Hot Shots Tennis](https://portlibrary.com/port/opentennis/) | PS2 | OpenTennis | FIZL0 | [FIZL0/opentennis](https://github.com/FIZL0/opentennis) | engine-reimplementation | GPL-3.0 | src, no iOS build files found | — / — |
| 80 | [ICO](https://portlibrary.com/port/ico-pc/) | PS2 | ico-pc | nathanialf | [nathanialf/ico-pc](https://github.com/nathanialf/ico-pc) | decompilation | MIT | src + iOS build + macOS CI | 15 / — |
| 81 | [Ignition](https://portlibrary.com/port/ignition-ios/) | PC | Ignition (xesf) | xesf | [xesf/ignition](https://github.com/xesf/ignition) | engine-reimplementation | GPL-3.0 | src + iOS build + macOS CI | — / 15.0 |
| 82 | [inFAMOUS](https://portlibrary.com/port/infamous-ios/) | PS3 | inFAMOUSreborn | username-promised-to-me-3000-years-ago | [username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon](https://github.com/username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon) | static-recompilation | none-found | src + iOS build files | 16 / 16.0 |
| 83 | [inFAMOUS 2](https://portlibrary.com/port/infamous2-ios/) | PS3 | inFAMOUS 2 for iOS | DevZer0D4Y | [DevZer0D4Y/inFAMOUS2-iOS](https://github.com/DevZer0D4Y/inFAMOUS2-iOS) | static-recompilation | MIT | src + iOS build files | 17 / 17.0 |
| 84 | [Ion Fury](https://portlibrary.com/port/ion-fury-ios/) | PC | eDukeiOS (Ion Fury) | arjunkl | [arjunkl/eDukeiOS](https://github.com/arjunkl/eDukeiOS) | native-ios-port | none-found | src + iOS build + macOS CI | — / 15.0 |
| 85 | [Jak and Daxter: The Precursor Legacy](https://portlibrary.com/port/ottsel/) | PS2 | Ottsel | chrissotraidis | [chrissotraidis/ottsel](https://github.com/chrissotraidis/ottsel) | decompilation | unrecognised-text | src + iOS build files | 18.5 / 18.5 |
| 86 | [Jak II](https://portlibrary.com/port/jak-ii-ios/) | PS2 | Dark Eco | zschwendi | [zschwendi/dark-eco](https://github.com/zschwendi/dark-eco) | decompilation | none-found | src + iOS build files | 26.5 / 26.5 |
| 87 | [Jet Set Radio Future](https://portlibrary.com/port/jsrf-unleashed/) | XBOX | JSRF Unleashed | JuMatt | [JuMatt/JetSetRadioFuture-Unleashed](https://github.com/JuMatt/JetSetRadioFuture-Unleashed) | static-recompilation | MIT | src, no iOS build files found | 15 / — |
| 88 | [JoJo's Bizarre Adventure: All-Star Battle R](https://portlibrary.com/port/jojo-asbr-ios/) | NSW | JoJoASBR-iOS | DevZer0D4Y | [DevZer0D4Y/JoJoASBR-iOS](https://github.com/DevZer0D4Y/JoJoASBR-iOS) | compatibility-runtime | MIT | src + iOS build files | 26 / 26.0 |
| 89 | [Joust](https://portlibrary.com/port/jaunt-joust/) | ARC | Jaunt | swifteves | [swifteves/JoustDecomp-AltStore](https://github.com/swifteves/JoustDecomp-AltStore) | decompilation | none-found | no buildable source | — / — |
| 90 | [Kill la Kill -IF-](https://portlibrary.com/port/kill-la-kill-if-ios/) | NSW | KLK -IF- for iPhone | DevZer0D4Y | [DevZer0D4Y/klk-ios](https://github.com/DevZer0D4Y/klk-ios) | compatibility-runtime | MIT | src + iOS build + macOS CI | 26 / 26.0 |
| 91 | [Kingdom Hearts](https://portlibrary.com/port/kingdom-hearts-ps2-ios/) | PS2 | Kingdom Hearts (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 92 | [Knuckles' Chaotix](https://portlibrary.com/port/chaotix-recompiled/) | 32X | Chaotix Recompiled | YuutaTsubasa | [YuutaTsubasa/ChaotixRecompiled](https://github.com/YuutaTsubasa/ChaotixRecompiled) | static-recompilation | MIT | src + iOS build files | — / 11.0, 15.0, 18.0 |
| 93 | [Left 4 Dead 2](https://portlibrary.com/port/l4d2-recomp-ios/) | 360 | L4D2 Recomp (+test build) | trishatiqui1224-ai | [trishatiqui1224-ai/L4D2_IOS](https://github.com/trishatiqui1224-ai/L4D2_IOS) | static-recompilation | none-found | src + iOS build + macOS CI | 16 / 16.4 |
| 94 | [Legacy of Kain: Blood Omen 2](https://portlibrary.com/port/blood-omen-2/) | PS2 | Blood Omen 2 Native iOS Port | yikalchev | [yikalchev/blood-omen-2-ios-port](https://github.com/yikalchev/blood-omen-2-ios-port) | experimental-proof-of-concept | none-found | no buildable source | 18 / — |
| 95 | [LEGO Island](https://portlibrary.com/port/isle-portable/) | PC | isle-portable | isledecomp team | [isledecomp/isle-portable](https://github.com/isledecomp/isle-portable) | decompilation | LGPL-3.0 | src + iOS build files | — / 12.0 |
| 96 | [Little Fighter 2](https://portlibrary.com/port/openlf2/) | PC | OpenLF2 | OpenLF2 | [OpenLF2/OpenLF2](https://github.com/OpenLF2/OpenLF2) | engine-reimplementation | MIT | src + iOS build + macOS CI | — / — |
| 97 | [Luanti](https://portlibrary.com/port/luanti-ios/) | PC | Luanti iOS Port | DancinCookie71 | [DancinCookie71/Luanti-iOS-Port](https://github.com/DancinCookie71/Luanti-iOS-Port) | native-ios-port | LGPL-2.1 | CI builder for upstream | — / — |
| 98 | [Mafia II](https://portlibrary.com/port/mafia2-ios/) | PC | Mafia II for iPhone | dedsec-reth0 | [dedsec-reth0/mafia2-ios](https://github.com/dedsec-reth0/mafia2-ios) | static-recompilation | none-found | src + iOS build files | 17 / — |
| 99 | [Marble Blast Gold, Platinum & Ultra](https://portlibrary.com/port/mbhaxe/) | PC | MBHaxe | RandomityGuy | [RandomityGuy/MBHaxe](https://github.com/RandomityGuy/MBHaxe) | engine-reimplementation | MIT | src + iOS build files | — / — |
| 100 | [Mario Kart 64](https://portlibrary.com/port/spaghettikart-ios/) | N64 | SpaghettiKart iOS | rebelancap | [rebelancap/SpaghettiKart-ios](https://github.com/rebelancap/SpaghettiKart-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 101 | [Mario Kart 8 Deluxe](https://portlibrary.com/port/mario-kart-8-deluxe-ios/) | NSW | Mush8 | c0co10 | [c0co10/mush8](https://github.com/c0co10/mush8) | compatibility-runtime | GPL-3.0 | src + iOS build + macOS CI | 26 / — |
| 102 | [Mega Man 64](https://portlibrary.com/port/megaman64-recompiled-mobile/) | N64 | Mega Man 64 Recompiled Mobile | DevZer0D4Y | [DevZer0D4Y/MegaMan64Recompiled-Mobile](https://github.com/DevZer0D4Y/MegaMan64Recompiled-Mobile) | static-recompilation | GPL-3.0 | src + iOS build files | 27 (guide) / 11.0, 16.0 |
| 103 | [Midnight Club 3: DUB Edition Remix](https://portlibrary.com/port/midnight-club-3-redub/) | XBOX | Midnight Club 3 ReDUB | dea7hsmiless | [dea7hsmiless/Midnight-Club-3-ReDUB](https://github.com/dea7hsmiless/Midnight-Club-3-ReDUB) | static-recompilation | MIT | src + iOS build files | — / 15.0 |
| 104 | [Midnight Club 3: DUB Edition Remix](https://portlibrary.com/port/midnight-club-3-redub/) | XBOX | Midnight3Metal | Prams43 | [Prams43/Midnight3Metal](https://github.com/Prams43/Midnight3Metal) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | — / 13.0 |
| 105 | [Midnight Club: Los Angeles](https://portlibrary.com/port/mcla-4ios/) | 360 | MCLA 4iOS | KoreanSeats1 | [KoreanSeats1/MCLA-4iOS](https://github.com/KoreanSeats1/MCLA-4iOS) | static-recompilation | GPL-3.0 | src + iOS build files | 18 / 18.0 |
| 106 | [Mindustry](https://portlibrary.com/port/mindustry-ios/) | PC | Mindustry iOS | FiresonZ | [FiresonZ/mindustry-ios-builder](https://github.com/FiresonZ/mindustry-ios-builder) | native-ios-port | GPL-3.0 | CI builder for upstream | — / — |
| 107 | [Minecraft: Java Edition](https://portlibrary.com/port/horizon-ios/) | PC | Horizon iOS | Jotspot | [Jotspot/horizon-ios](https://github.com/Jotspot/horizon-ios) | engine-reimplementation | MIT | src + iOS build + macOS CI | 16 / 16.0 |
| 108 | [Minecraft: Java Edition](https://portlibrary.com/port/horizon-ios/) | PC | Horizon for iOS & iPadOS | Kelly-Inc | [Kelly-Inc/horizon-ios](https://github.com/Kelly-Inc/horizon-ios) | engine-reimplementation | LGPL-3.0 | src + iOS build + macOS CI | 16 / 16.0 |
| 109 | [Minecraft: Java Edition](https://portlibrary.com/port/horizon-ios/) | PC | Horizon iOS Bedrock-style controls | Sparkkilyy | [Sparkkilyy/horizon-ios](https://github.com/Sparkkilyy/horizon-ios) | engine-reimplementation | MIT | src + iOS build + macOS CI | 16 / 15.0 |
| 110 | [Minecraft: Java Edition](https://portlibrary.com/port/horizon-ios/) | PC | Horizon Pocket Edition | shopifygav222 | [shopifygav222/horizon-pocket-edition-ios](https://github.com/shopifygav222/horizon-pocket-edition-ios) | engine-reimplementation | MIT | src + iOS build + macOS CI | 16 / 16.0 |
| 111 | [Minecraft: Legacy Console Edition](https://portlibrary.com/port/mclce-ios/) | — | MCLCE-iOS | dtentiion | [dtentiion/MCLCE-iOS](https://github.com/dtentiion/MCLCE-iOS) | native-ios-port | none-found | src + iOS build + macOS CI | 14 / — |
| 112 | [Minecraft: Story Mode](https://portlibrary.com/port/minecraft-story-mode-ios/) | NSW | MCSM for iOS | DevZer0D4Y | [DevZer0D4Y/MinecraftStoryMode-iOS](https://github.com/DevZer0D4Y/MinecraftStoryMode-iOS) | static-recompilation | MIT | src + iOS build files | — / — |
| 113 | [Minecraft: Xbox 360 Edition](https://portlibrary.com/port/mcx360-edition-ios/) | 360 | MCX360 Edition | DevZer0D4Y | [DevZer0D4Y/MCX360-EDITION](https://github.com/DevZer0D4Y/MCX360-EDITION) | static-recompilation | BSD-3-Clause | src + iOS build files | 16 / — |
| 114 | [Minecraft: Xbox One Edition](https://portlibrary.com/port/minecraft-xbox-one-edition-ios/) | ONE | MCXONE-iOS | DevZer0D4Y | [DevZer0D4Y/MCXONE-iOS](https://github.com/DevZer0D4Y/MCXONE-iOS) | static-recompilation | none-found | src + iOS build + macOS CI | 16.4 / 16.4 |
| 115 | [Monster Hunter Generations Ultimate](https://portlibrary.com/port/mhgu-recomp-ios/) | NSW | MHGU Recomp iOS | cerroverb | [cerroverb/MHGURecomp-iOS](https://github.com/cerroverb/MHGURecomp-iOS) | static-recompilation | MIT | src + iOS build + macOS CI | 15 / — |
| 116 | [Monster Hunter Generations Ultimate](https://portlibrary.com/port/mhgu-recomp-ios/) | NSW | MHGURecomp-iOS (WiseManChris) | WiseManChris | [WiseManChris/MHGURecomp-iOS](https://github.com/WiseManChris/MHGURecomp-iOS) | static-recompilation | MIT | src + iOS build + macOS CI | 15 / — |
| 117 | [Monster Hunter Generations Ultimate](https://portlibrary.com/port/mhgu-recomp-ios/) | NSW | MHGU iOS Recomp (Moka Edition) | mokaillustra | [mokaillustra/mhgu-recomp-ios](https://github.com/mokaillustra/mhgu-recomp-ios) | static-recompilation | unrecognised-text | src + iOS build + macOS CI | 15 / — |
| 118 | [Mortal Kombat: Shaolin Monks](https://portlibrary.com/port/mortal-kombat-shaolin-monks-ps2-ios/) | PS2 | MK Shaolin Monks (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 17 / — |
| 119 | [MX Unleashed](https://portlibrary.com/port/mx-unleashed-ios/) | PS2 | openMX | FIZL0 | [FIZL0/openmx](https://github.com/FIZL0/openmx) | engine-reimplementation | GPL-3.0 | src, no iOS build files found | — / — |
| 120 | [Naruto Shippuden: Ultimate Ninja 4](https://portlibrary.com/port/naruto-ultimate-ninja-4-ps2-ios/) | PS2 | Naruto UN4 (iSolution) | iSolution | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple)<br>[royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | static-recompilation | MIT | src + iOS build files | 18 / — |
| 121 | [Naruto Shippuden: Ultimate Ninja 5](https://portlibrary.com/port/naruto-ultimate-ninja-5-ps2-ios/) | PS2 | Naruto UN5 (iSolution) | iSolution | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | none-found | prebuilt IPAs only ⚠ | 17 / — |
| 122 | [NBA Showtime: NBA on NBC](https://portlibrary.com/port/nba-showtime-ios/) | ARC | NBA Showtime (NativePorts) | DevZer0D4Y | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0 |
| 123 | [Need for Speed: Carbon](https://portlibrary.com/port/speedbreaker-carbon/) | 360 | SpeedBreaker Carbon | SpeedBreakerProject | [SpeedBreakerProject/speedbreaker-carbon](https://github.com/SpeedBreakerProject/speedbreaker-carbon) | static-recompilation | GPL-3.0 | src + iOS build files | — / 17.0 |
| 124 | [Need for Speed: Most Wanted (PS2 Edition)](https://portlibrary.com/port/need-for-speed-most-wanted-ps2-ios/) | PS2 | NFS MW PS2 (iSolution) | iSolution | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | none-found | prebuilt IPAs only ⚠ | 18 / — |
| 125 | [Need for Speed: Most Wanted (Xbox 360 Edition)](https://portlibrary.com/port/speedbreaker/) | 360 | SpeedBreaker | SpeedBreaker Project | [SpeedBreakerProject/speedbreaker](https://github.com/SpeedBreakerProject/speedbreaker) | static-recompilation | GPL-3.0 | src + iOS build files | 18 / 17.0 |
| 126 | [Need for Speed: Most Wanted (Xbox 360 Edition)](https://portlibrary.com/port/speedbreaker/) | 360 | NFSMW iOS | bep1s69 | [bep1s69/nfsmw-ios](https://github.com/bep1s69/nfsmw-ios) | static-recompilation | GPL-3.0 | src + iOS build files | 18 / — |
| 127 | [Need for Speed: Underground 2](https://portlibrary.com/port/nfsu2-ios/) | XBOX | NFSU2 for iPhone & iPad | DevZer0D4Y | [DevZer0D4Y/nfsu2-ios](https://github.com/DevZer0D4Y/nfsu2-ios) | static-recompilation | none-found | src + iOS build files ⚠ | 16 (17 for Metal) / — |
| 128 | [NieR Gestalt](https://portlibrary.com/port/nier-gestalt/) | 360 | NieR Gestalt iOS (Lite) | Wahadinho | [Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS](https://github.com/Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS) | static-recompilation | GPL-3.0 | src + iOS build files | 27 (guide) / 16.0 |
| 129 | [osu!](https://portlibrary.com/port/osu-lazer-ios/) | PC | osu!(lazer) for iOS | ppy | [ppy/osu](https://github.com/ppy/osu) | native-ios-port | MIT | src + iOS build files | — / — |
| 130 | [OutRunners](https://portlibrary.com/port/outrunners-port/) | SEGA | OutRunners Port | cheviman | [cheviman/outrunners-port](https://github.com/cheviman/outrunners-port) | decompilation | BSD-3-Clause | src + iOS build + macOS CI | — / 11.0, 13.0 |
| 131 | [P.T.](https://portlibrary.com/port/pt-ios/) | PS4 | P.T. PC Port | ignusloki | [ignusloki/pt-pc](https://github.com/ignusloki/pt-pc) | engine-reimplementation | GPL-3.0 | src + iOS build files | 17 / 14.0 |
| 132 | [Paper Mario](https://portlibrary.com/port/paperboat-ios/) | N64 | PaperBoat iOS | rebelancap | [rebelancap/PaperBoat-ios](https://github.com/rebelancap/PaperBoat-ios) | decompilation | MIT | overlay/scripts over upstream | 16.3 / — |
| 133 | [Paper Mario: The Thousand-Year Door](https://portlibrary.com/port/paper-cut/) | GC | Paper Cut | LLCOOLT | [LLCOOLT/paper-cut](https://github.com/LLCOOLT/paper-cut) | decompilation | MIT | src + iOS build + macOS CI | — / 12.0, 14.0 |
| 134 | [Peggle 2](https://portlibrary.com/port/peggle-2-recomp/) | 360 | Peggle 2 Recomp | Goaisim | [Goaisim/Peggle-2-Recomp](https://github.com/Goaisim/Peggle-2-Recomp) | static-recompilation | MIT | src + iOS build + macOS CI | — / 16.0 |
| 135 | [Perfect Dark](https://portlibrary.com/port/perfect-dark-ios/) | N64 | Perfect Dark iOS | rebelancap | [rebelancap/perfect-dark-ios](https://github.com/rebelancap/perfect-dark-ios) | decompilation | MIT | src + iOS build files | 15 / 15.0 |
| 136 | [Persona 4 Golden](https://portlibrary.com/port/p4g-ios/) | NSW | Persona 4 Golden for iOS | DevZer0D4Y | [DevZer0D4Y/P4G-iOS](https://github.com/DevZer0D4Y/P4G-iOS) | static-recompilation | MIT | src + iOS build files | — / — |
| 137 | [Pharaoh + Cleopatra](https://portlibrary.com/port/emerald-tablet/) | PC | Emerald Tablet | chrissotraidis | [chrissotraidis/emeraldtablet](https://github.com/chrissotraidis/emeraldtablet) | engine-reimplementation | AGPL-3.0 | overlay/scripts over upstream | 15 / — |
| 138 | [Plants vs. Zombies](https://portlibrary.com/port/pvz-portable-ios/) | PC | PvZ Portable | wszqkzqk | [wszqkzqk/PvZ-Portable](https://github.com/wszqkzqk/PvZ-Portable) | engine-reimplementation | GPL-3.0, LGPL-3.0 | src + iOS build + macOS CI | 16.4 / 16.4 |
| 139 | [Pokemon Black and White](https://portlibrary.com/port/eidos/) | DS | eidos | Project Holon | [Project-Holon/eidos](https://github.com/Project-Holon/eidos) | decompilation | MIT | src + iOS build + macOS CI | 15 / — |
| 140 | [Pokemon Gold, Silver & Crystal](https://portlibrary.com/port/gen2recomped/) | GBC | Gen2Recomped | UNDERdecoded | [UNDERdecoded/Gen2Recomped](https://github.com/UNDERdecoded/Gen2Recomped) | engine-reimplementation | unrecognised-text | src + iOS build + macOS CI | — / 10.0, 11.0 |
| 141 | [Pokemon Mystery Dungeon: Explorers of Sky](https://portlibrary.com/port/sky-recompiled/) | DS | SkyRecompiled | DarthMDev | [DarthMDev/pmd-sky-recomp](https://github.com/DarthMDev/pmd-sky-recomp) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | — / — |
| 142 | [Pokemon Red, Blue & Yellow](https://portlibrary.com/port/gen1recomp/) | GB | Gen1Recomp / G1R Deluxe | bryanthaboi | [bryanthaboi/gen1recomp](https://github.com/bryanthaboi/gen1recomp) | engine-reimplementation | GPL-3.0 | src + iOS build + macOS CI | — / 10.0, 11.0, 12.1 |
| 143 | [Pokemon Stadium](https://portlibrary.com/port/annepad/) | N64 | AnnePad | chrissotraidis | [chrissotraidis/annepad](https://github.com/chrissotraidis/annepad) | static-recompilation | GPL-3.0 | src + iOS build files | 16 / — |
| 144 | [Prototype](https://portlibrary.com/port/prototype-ios/) | 360 | Prototype iOS | hyc1743 | **none linked** | static-recompilation | n/a | no source | 26 / — |
| 145 | [Psi-Ops: The Mindgate Conspiracy](https://portlibrary.com/port/psi-ops-ios/) | XBOX | Psi-Ops iOS & macOS Native Port | Wahadinho | [Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port](https://github.com/Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port) | static-recompilation | GPL-2.0 | src + iOS build files | — / — |
| 146 | [Quake](https://portlibrary.com/port/vkquake-ios/) | PC | vkQuake iOS | rebelancap | [rebelancap/vkQuake-ios](https://github.com/rebelancap/vkQuake-ios) | native-ios-port | GPL-2.0 | src + iOS build files | 16 / 16.0 |
| 147 | [Quake 4](https://portlibrary.com/port/openq4-ios/) | PC | OpenQ4 iOS | rebelancap | [rebelancap/openQ4-ios](https://github.com/rebelancap/openQ4-ios) | native-ios-port | GPL-3.0 | src + iOS build files | 16 / 16.0 |
| 148 | [Quake II](https://portlibrary.com/port/q2repro-ios/) | PC | Q2REPRO iOS | rebelancap | [rebelancap/q2repro-ios](https://github.com/rebelancap/q2repro-ios) | native-ios-port | GPL-2.0 | src + iOS build files | 15 / — |
| 149 | [Quake III Arena](https://portlibrary.com/port/quake3e-ios/) | PC | Quake3e iOS | rebelancap | [rebelancap/quake3e-ios](https://github.com/rebelancap/quake3e-ios) | native-ios-port | GPL-2.0 | src + iOS build files | 16 / 16.0 |
| 150 | [R.E.P.O.](https://portlibrary.com/port/repo-mobile-ios/) | PC | R.E.P.O. Mobile | Zhes-20 | [Zhes-20/R.E.P.O.E.V.R](https://github.com/Zhes-20/R.E.P.O.E.V.R) | experimental-proof-of-concept | none-found | no buildable source | — / — |
| 151 | [Ratchet & Clank](https://portlibrary.com/port/openrac-ios/) | PS2 | OpenRAC iOS | SubhanHabib | [SubhanHabib/OpenRAC-iOS](https://github.com/SubhanHabib/OpenRAC-iOS) | decompilation | GPL-3.0, unrecognised-text | src + iOS build + macOS CI | 17 / — |
| 152 | [Rayman Legends](https://portlibrary.com/port/rayman-legends/) | 360 | Rayman Legends iOS | E5N97 | [E5N97/Rayman-legends-iOS](https://github.com/E5N97/Rayman-legends-iOS) | static-recompilation | none-found | src + iOS build files | 17 / 17.0 |
| 153 | [Resident Evil 4](https://portlibrary.com/port/nightjar-re4/) | GC | Nightjar | st4rwhx | [st4rwhx/Resident-Evil-4-Native-Port](https://github.com/st4rwhx/Resident-Evil-4-Native-Port) | decompilation | CC0-1.0 | src + iOS build files | 16 / 16.0 |
| 154 | [Rhythm Heaven Groove](https://portlibrary.com/port/rhythm-heaven-groove/) | NSW | Rhythm Heaven Groove iOS shell | yunzhe2763991572-byte | [yunzhe2763991572-byte/rhythm-heaven-ios-shell](https://github.com/yunzhe2763991572-byte/rhythm-heaven-ios-shell) | compatibility-runtime | MIT | src + iOS build + macOS CI | 26 / — |
| 155 | [Rigs of Rods](https://portlibrary.com/port/rigs-of-rods-ios/) | PC | Rigs of Rods for iOS | wayl-t | [wayl-t/Rigs-of-Rods-for-iOS](https://github.com/wayl-t/Rigs-of-Rods-for-iOS) | native-ios-port | GPL-3.0 | src + iOS build + macOS CI | — / 16.0 |
| 156 | [Sakura Wars: So Long, My Love](https://portlibrary.com/port/sakura-wars-rebloom/) | PS2 | Sakura Wars Rebloom | dea7hsmiless | [dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom](https://github.com/dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom) | static-recompilation | MIT | src + iOS build files | — / — |
| 157 | [ScummVM](https://portlibrary.com/port/scummvm/) | PC | ScummVM | ScummVM team | [scummvm/scummvm](https://github.com/scummvm/scummvm) | engine-reimplementation | GPL-3.0 | src + iOS build + macOS CI | — / — |
| 158 | [SEGA Superstars Tennis](https://portlibrary.com/port/sega-superstars-tennis-ios/) | 360 | SEGA Superstars Tennis iOS | DevZer0D4Y | [DevZer0D4Y/SegaSuperstarsTennis-iOS](https://github.com/DevZer0D4Y/SegaSuperstarsTennis-iOS) | static-recompilation | none-found | src + iOS build files | 15 / — |
| 159 | [Serious Sam: The First & Second Encounter](https://portlibrary.com/port/serious-sam-classic-ios/) | PC | Serious Sam Classic for iPhone | sithewok13-dev | [sithewok13-dev/SeriousSamClassic](https://github.com/sithewok13-dev/SeriousSamClassic) | native-ios-port | GPL-2.0 | src + iOS build + macOS CI | 15 / — |
| 160 | [Shadow the Hedgehog](https://portlibrary.com/port/shadow-the-hedgehog-ios/) | XBOX | EdgyiOS | hiperema | [hiperema95-ctrl/edgyios](https://github.com/hiperema95-ctrl/edgyios) | static-recompilation | none-found | src + iOS build + macOS CI | 17 / — |
| 161 | [Silent Hill](https://portlibrary.com/port/silent-hill-pc/) | PS1 | sh1pc | SlickAmogus | [SlickAmogus/sh1pc](https://github.com/SlickAmogus/sh1pc) | decompilation | GPL-3.0 | src + iOS build + macOS CI | — / — |
| 162 | [Silent Hill](https://portlibrary.com/port/silent-hill-pc/) | PS1 | Silent Hill Online | SlickAmogus | [SlickAmogus/silenthill-online](https://github.com/SlickAmogus/silenthill-online) | decompilation | GPL-3.0 | src + iOS build + macOS CI | — / — |
| 163 | [SimCity](https://portlibrary.com/port/urban-recomp/) | SNES | Urban Recomp | kandowontu2 | [kandowontu2/UrbanRecomp](https://github.com/kandowontu2/UrbanRecomp) | static-recompilation | MIT | src + iOS build + macOS CI | — / 11.0, 14.0 |
| 164 | [Skate 2](https://portlibrary.com/port/skate-2-ios/) | 360 | Skate 2 iOS | DevZer0D4Y | [DevZer0D4Y/Skate2-iOS](https://github.com/DevZer0D4Y/Skate2-iOS) | static-recompilation | none-found | src + iOS build files | 15 / — |
| 165 | [Skate 3](https://portlibrary.com/port/skate3-recomp-ios/) | 360 | Skate 3 Recomp for iPhone | andrewnakas | [andrewnakas/skate3-ios-setup](https://github.com/andrewnakas/skate3-ios-setup) | static-recompilation | MIT | overlay/scripts over upstream | — / — |
| 166 | [Slam 'n Jam '96 Featuring Magic & Kareem](https://portlibrary.com/port/slam-n-jam-96-ios/) | PS1 | Slam n Jam 96 (NativePorts) | DevZer0D4Y | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0 |
| 167 | [Sly 2: Band of Thieves](https://portlibrary.com/port/sly-2-ios/) | PS2 | SafeHouse (Sly 2) | FridiNaTor1 | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation | none-found | src + iOS build + macOS CI | — / 15.0 |
| 168 | [Sly 3: Honor Among Thieves](https://portlibrary.com/port/sly-3-ios/) | PS2 | SafeHouse (Sly 3) | FridiNaTor1 | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation | none-found | src + iOS build + macOS CI | — / 15.0 |
| 169 | [Sly Cooper and the Thievius Raccoonus](https://portlibrary.com/port/sly-cooper-ios/) | PS2 | SafeHouse (Sly 1) | FridiNaTor1 | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation | none-found | src + iOS build + macOS CI | — / 15.0 |
| 170 | [Sonic CD](https://portlibrary.com/port/rsdkv3-sonic-cd-ios/) | SEGA | RSDKv3 for iOS | RadiantDelux | [RadiantDelux/RSDKv3-Decompilation-iOS](https://github.com/RadiantDelux/RSDKv3-Decompilation-iOS) | decompilation | unrecognised-text | src + iOS build + macOS CI | 13 / 13.0 |
| 171 | [Sonic Free Riders](https://portlibrary.com/port/sonic-free-riders-ios/) | 360 | Sonic Free Riders for iPhone | DevZer0D4Y | [DevZer0D4Y/SonicFreeRiders-iOS](https://github.com/DevZer0D4Y/SonicFreeRiders-iOS) | static-recompilation | GPL-3.0 | src + iOS build files | 15 / — |
| 172 | [Sonic Free Riders](https://portlibrary.com/port/sonic-free-riders-ios/) | 360 | Free Riders Recompiled | YuutaTsubasa | [YuutaTsubasa/Free-Riders-Recompiled](https://github.com/YuutaTsubasa/Free-Riders-Recompiled) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | 15 / 14.0, 16.3, 18.0 |
| 173 | [Sonic Generations](https://portlibrary.com/port/sonic-generations-ios/) | 360 | Sonic Generations for iPhone and iPad | DevZer0D4Y | [DevZer0D4Y/SonicGenerations-iOS](https://github.com/DevZer0D4Y/SonicGenerations-iOS) | static-recompilation | none-found | src + iOS build files | 15 / — |
| 174 | [Sonic Mania](https://portlibrary.com/port/sonic-mania-ios/) | NSW | RSDKv5 for iOS | WamWooWam | [WamWooWam/RSDKv5-Decompilation](https://github.com/WamWooWam/RSDKv5-Decompilation) | decompilation | unrecognised-text | src + iOS build files | 13 / — |
| 175 | [Sonic the Hedgehog 2006](https://portlibrary.com/port/marathon-recompiled-ios/) | 360 | Marathon Recompiled for iOS | DevZer0D4Y | [DevZer0D4Y/MarathonRecompilediOS](https://github.com/DevZer0D4Y/MarathonRecompilediOS) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | 17 / — |
| 176 | [Sonic Unleashed](https://portlibrary.com/port/unleashed-recompiled-ios/) | 360 | Unleashed Recompiled iOS | DevZer0D4Y | [DevZer0D4Y/UnleashedRecompilediOS](https://github.com/DevZer0D4Y/UnleashedRecompilediOS) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | 15 / 15.0 |
| 177 | [Sonic Unleashed](https://portlibrary.com/port/unleashed-recompiled-ios/) | 360 | UnleashedRecomp-iOS | Markos-Th09 | [Markos-Th09/UnleashedRecomp-iOS](https://github.com/Markos-Th09/UnleashedRecomp-iOS) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | 15 / — |
| 178 | [Spider-Man: Edge of Time](https://portlibrary.com/port/spider-man-edge-of-time/) | 360 | Edge of Time iOS (Fix 3 Mobile) | PortLibrary | [PortLibrary/edge-of-time-ios](https://github.com/PortLibrary/edge-of-time-ios) | static-recompilation | BSD-3-Clause | src + iOS build files | 18 / — |
| 179 | [Star Fox](https://portlibrary.com/port/starfox-enhanced/) | SNES | Star Fox Enhanced | kandowontu2 | [kandowontu2/starfox-enhanced](https://github.com/kandowontu2/starfox-enhanced) | native-ios-port | GPL-3.0 | src + iOS build + macOS CI | — / 11.0 |
| 180 | [Star Fox 64](https://portlibrary.com/port/starship-ios/) | N64 | Starship iOS | rebelancap | [rebelancap/Starship-ios](https://github.com/rebelancap/Starship-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 181 | [Star Wars Jedi Knight: Dark Forces II](https://portlibrary.com/port/openjkdf2-ios/) | PC | OpenJKDF2 iOS | sithewok13-dev | [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | decompilation | ISC | src + iOS build + macOS CI | 18 / 18.0 |
| 182 | [Star Wars Jedi Knight: Mysteries of the Sith](https://portlibrary.com/port/openjkdf2-mots-ios/) | PC | OpenMoTS iOS | sithewok13-dev | [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | decompilation | ISC | src + iOS build + macOS CI | 18 / 18.0 |
| 183 | [Star Wars: Shadows of the Empire](https://portlibrary.com/port/sote-ios/) | N64 | Shadows of the Empire for iOS | sithewok13-dev | [sithewok13-dev/sote-ios](https://github.com/sithewok13-dev/sote-ios) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | — / 16.0 |
| 184 | [StarCraft](https://portlibrary.com/port/koprulu-sector/) | PC | Koprulu Sector | n0madic | [n0madic/KopruluSector](https://github.com/n0madic/KopruluSector) | engine-reimplementation | MIT | src + iOS build files | — / — |
| 185 | [Sunset Riders](https://portlibrary.com/port/sunset-riders-port/) | ARC | Sunset Riders Port | cheviman | [cheviman/sunset-port](https://github.com/cheviman/sunset-port) | decompilation | BSD-3-Clause | src + iOS build + macOS CI | — / 11.0, 13.0 |
| 186 | [Super Mario 64](https://portlibrary.com/port/ghostship-ios/) | N64 | Ghostship iOS | rebelancap | [rebelancap/Ghostship-ios](https://github.com/rebelancap/Ghostship-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 187 | [Super Mario 64](https://portlibrary.com/port/ghostship-ios/) | N64 | sm64coopdx iOS | LeoManrique | [LeoManrique/sm64coopdx-ios](https://github.com/LeoManrique/sm64coopdx-ios) | decompilation | none-found | src + iOS build + macOS CI | 15 / 15.0 |
| 188 | [Super Mario Galaxy](https://portlibrary.com/port/galaxypad/) | Wii | GalaxyPad | chrissotraidis | [chrissotraidis/galaxypad](https://github.com/chrissotraidis/galaxypad) | decompilation | GPL-3.0 | src + iOS build + macOS CI | 16 / 16.0 |
| 189 | [Super Mario Odyssey](https://portlibrary.com/port/super-mario-odyssey-ios/) | NSW | Super Mario Odyssey for iPhone & iPad | NicholasDominici | [NicholasDominici/super-mario-odyssey-ios](https://github.com/NicholasDominici/super-mario-odyssey-ios) | compatibility-runtime | MIT | src + iOS build + macOS CI | 26 / — |
| 190 | [Super Mario Odyssey](https://portlibrary.com/port/super-mario-odyssey-ios/) | NSW | smo-ios | u4pak | [u4pak/smo-ios](https://github.com/u4pak/smo-ios) | compatibility-runtime | MIT | src + iOS build + macOS CI | — / — |
| 191 | [Super Mario Strikers](https://portlibrary.com/port/ballpad/) | GC | BallPad | chrissotraidis | [chrissotraidis/ballpad](https://github.com/chrissotraidis/ballpad) | decompilation | GPL-3.0, unrecognised-text | src + iOS build files | 17 / 17.0 |
| 192 | [Super Smash Bros. Melee](https://portlibrary.com/port/melee-pc/) | GC | melee-pc | 999sian | [999sian/melee-pc](https://github.com/999sian/melee-pc) | decompilation | none-found | src + iOS build + macOS CI | — / — |
| 193 | [Super Street Fighter II Turbo](https://portlibrary.com/port/ssf2t-ios/) | ARC | SSF2T (NativePorts) | DevZer0D4Y | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0 |
| 194 | [Tekken 6](https://portlibrary.com/port/tekken-6-ios/) | 360 | Tekken 6 Recompiled | trishatiqui1224-ai | [trishatiqui1224-ai/tekken6-ios](https://github.com/trishatiqui1224-ai/tekken6-ios) | static-recompilation | none-found | src + iOS build + macOS CI ⚠ | 16 / 16.4 |
| 195 | [Tekken Tag Tournament 2: Wii U Edition](https://portlibrary.com/port/tekken-tag-tournament-2/) | WiiU | TTT2 iOS | PortLibrary | [PortLibrary/TTT2-iOS](https://github.com/PortLibrary/TTT2-iOS) | static-recompilation | MIT | src + iOS build files | 17 / — |
| 196 | [The Elder Scrolls II: Daggerfall](https://portlibrary.com/port/daggerpad/) | PC | DaggerPad | chrissotraidis | [chrissotraidis/daggerpad](https://github.com/chrissotraidis/daggerpad) | engine-reimplementation | MIT | src, no iOS build files found | 15 / — |
| 197 | [The Elder Scrolls III: Morrowind](https://portlibrary.com/port/openmw-ios/) | PC | OpenMW for iOS | arjunyerevan95-dot | [arjunyerevan95-dot/OpenMWiOS](https://github.com/arjunyerevan95-dot/OpenMWiOS) | experimental-proof-of-concept | none-found | no buildable source | 16.3 / — |
| 198 | [The Legend of Sword and Fairy](https://portlibrary.com/port/sdlpal/) | PC | SDLPAL | SDLPAL team | [sdlpal/sdlpal](https://github.com/sdlpal/sdlpal) | engine-reimplementation | GPL-3.0 | src + iOS build + macOS CI | — / 12.0 |
| 199 | [The Legend of Zelda: Majora's Mask](https://portlibrary.com/port/2ship2harkinian-ios/) | N64 | 2 Ship 2 Harkinian iOS | rebelancap | [rebelancap/2ship2harkinian-ios](https://github.com/rebelancap/2ship2harkinian-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 200 | [The Legend of Zelda: Majora's Mask](https://portlibrary.com/port/2ship2harkinian-ios/) | N64 | 2 Ship 2 Harkinian Ports | Linkzenic | [linkzenic/2ship2harkinian-Ports](https://github.com/linkzenic/2ship2harkinian-Ports) | decompilation | CC0-1.0 | src + iOS build + macOS CI | 15 / 10.15 |
| 201 | [The Legend of Zelda: Ocarina of Time](https://portlibrary.com/port/shipwright-ios/) | N64 | Ship of Harkinian iOS | rebelancap | [rebelancap/Shipwright-ios](https://github.com/rebelancap/Shipwright-ios) | decompilation | MIT | overlay/scripts over upstream | 15 / — |
| 202 | [The Legend of Zelda: Ocarina of Time 3D](https://portlibrary.com/port/ocarina-retuned/) | 3DS | Ocarina ReTuned | OTPR26 | [OTPR26/Ocarina-ReTuned](https://github.com/OTPR26/Ocarina-ReTuned) | static-recompilation | none-found | src + iOS build + macOS CI | — / 15.0 |
| 203 | [The Legend of Zelda: The Wind Waker](https://portlibrary.com/port/bluewake/) | GC | BlueWake | chrissotraidis | [chrissotraidis/bluewake](https://github.com/chrissotraidis/bluewake) | static-recompilation | GPL-3.0 | src + iOS build + macOS CI | — / 17.0 |
| 204 | [The Legend of Zelda: Twilight Princess](https://portlibrary.com/port/dusklight/) | GC | Dusklight | Twilit Realm team | [TwilitRealm/dusklight](https://github.com/TwilitRealm/dusklight) | decompilation | CC0-1.0 | src + iOS build + macOS CI | — / — |
| 205 | [The Simpsons Arcade Game](https://portlibrary.com/port/simpsons-arcade-port/) | ARC | The Simpsons Arcade Port | cheviman | [cheviman/simpsons-port](https://github.com/cheviman/simpsons-port) | decompilation | BSD-3-Clause | src + iOS build + macOS CI | — / 11.0, 13.0 |
| 206 | [The Simpsons Game](https://portlibrary.com/port/the-simpsons-game-ios/) | 360 | The Simpsons Game iOS | DevZer0D4Y | [DevZer0D4Y/TheSimpsonsGame-iOS](https://github.com/DevZer0D4Y/TheSimpsonsGame-iOS) | static-recompilation | GPL-3.0 | src + iOS build files | 16 / — |
| 207 | [The Simpsons: Hit & Run](https://portlibrary.com/port/simpsons-hit-and-run-ios/) | PC | The Simpsons: Hit & Run iOS Port | creeper4004 | [creeper4004/The-Simpsons-Hit-and-Run-iOS](https://github.com/creeper4004/The-Simpsons-Hit-and-Run-iOS) | native-ios-port | none-found | src + iOS build files | 15 / 10.0, 10.13, 11.0, 15.0, 16.0 |
| 208 | [Tom Clancy's Ghost Recon 2](https://portlibrary.com/port/ghost-recon-2-ios/) | XBOX | Ghost Recon 2 Universal iOS Port | Wahadinho | [Wahadinho/Ghost-Recon-2-OG-Xbox-native-port-to-MacOS-iOS](https://github.com/Wahadinho/Ghost-Recon-2-OG-Xbox-native-port-to-MacOS-iOS) | static-recompilation | MIT | overlay/scripts over upstream | 15 / — |
| 209 | [Tom Clancy's Ghost Recon 2: Summit Strike](https://portlibrary.com/port/ghost-recon-2-summit-strike-ios/) | XBOX | Summit Strike iOS & iPadOS Port | Wahadinho | [Wahadinho/Ghost-Recon-2-Summit-Strike-Native-OG-Xbox-Port-for-MacOS-iOS](https://github.com/Wahadinho/Ghost-Recon-2-Summit-Strike-Native-OG-Xbox-Port-for-MacOS-iOS) | static-recompilation | MIT | overlay/scripts over upstream | 15 / — |
| 210 | [Tom Clancy's Splinter Cell: Double Agent](https://portlibrary.com/port/splinter-cell-double-agent-ios/) | XBOX | SCDA iOS Port | Wahadinho | [wahadinho/scda-xberecomp-iosport](https://github.com/wahadinho/scda-xberecomp-iosport) | static-recompilation | MIT | src + iOS build files | — / 15.0 |
| 211 | [Tomb Raider](https://portlibrary.com/port/openlara/) | PS1 | OpenLara | XProger | [XProger/OpenLara](https://github.com/XProger/OpenLara) | engine-reimplementation | BSD-2-Clause | src + iOS build files | — / 10.0 |
| 212 | [Tony Hawk's Pro Skater 2](https://portlibrary.com/port/thps2-ios/) | DC | THPS2 (NativePorts) | DevZer0D4Y | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0 |
| 213 | [Torchlight](https://portlibrary.com/port/torchlight-rekindled/) | PC | Torchlight Rekindled | GreenSwampDweller | [GreenSwampDweller/torchlight-rekindled](https://github.com/GreenSwampDweller/torchlight-rekindled) | engine-reimplementation | GPL-3.0 | src + iOS build files | — / 15.0 |
| 214 | [Transport Tycoon Deluxe](https://portlibrary.com/port/openttd/) | PC | OpenTTDPad | chrissotraidis | [chrissotraidis/OpenTTDPad](https://github.com/chrissotraidis/OpenTTDPad) | engine-reimplementation | GPL-2.0 | src + iOS build + macOS CI | 17 / 10.15, 17.0 |
| 215 | [Tyrian 2000](https://portlibrary.com/port/opentyrian2000/) | PC | OpenTyrian2000 | andyvand | [andyvand/opentyrian2000](https://github.com/andyvand/opentyrian2000) | engine-reimplementation | GPL-2.0 | src + iOS build files | — / 11.0, 18.2 |
| 216 | [Ultimate Mortal Kombat 3](https://portlibrary.com/port/umk3-ios/) | ARC | UMK3 (NativePorts) | DevZer0D4Y | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0 |
| 217 | [Umineko: The Symphony of Catbox and Dreams](https://portlibrary.com/port/open-catbox/) | NSW | Open Catbox Project | vVKamiVv | [vVKamiVv/Open-Catbox-Project](https://github.com/vVKamiVv/Open-Catbox-Project) | engine-reimplementation | MPL-2.0 | src + iOS build + macOS CI | — / 15.0 |
| 218 | [Unreal Tournament](https://portlibrary.com/port/utp/) | PC | UTP | chrissotraidis | [chrissotraidis/utp](https://github.com/chrissotraidis/utp) | compatibility-runtime | MIT | src + iOS build files | 17 / 17.0 |
| 219 | [Unreal Tournament 3](https://portlibrary.com/port/ut3-ios/) | 360 | UT3 for iPhone | DevZer0D4Y | [DevZer0D4Y/UT3-iOS](https://github.com/DevZer0D4Y/UT3-iOS) | static-recompilation | none-found | src + iOS build files | 15 / — |
| 220 | [VA-11 HALL-A: Cyberpunk Bartender Action](https://portlibrary.com/port/va-11-hall-a/) | NSW | VA-11 HALL-A iOS | vecStardo | [vecStardo/VA-11_ns2ios](https://github.com/vecStardo/VA-11_ns2ios) | compatibility-runtime | MIT | src + iOS build files | 16 / 16.0, 26.0, 26.4 |
| 221 | [Viva Pinata: Trouble in Paradise](https://portlibrary.com/port/retip/) | 360 | ReTiP | SolarCookies | [SolarCookies/TiP-Recomp](https://github.com/SolarCookies/TiP-Recomp) | static-recompilation | none-found | src, no iOS build files found | — / — |
| 222 | [Warcraft II: Tides of Darkness](https://portlibrary.com/port/peonpad/) | PC | PeonPad | chrissotraidis | [chrissotraidis/peonpad](https://github.com/chrissotraidis/peonpad) | engine-reimplementation | GPL-2.0 | src + iOS build files | 16 / 16.0 |
| 223 | [White Album 2](https://portlibrary.com/port/white-album-2-mobile/) | PC | White Album 2 Mobile | arewhyand | [arewhyand/white-album-2-mobile-port](https://github.com/arewhyand/white-album-2-mobile-port) | engine-reimplementation | LGPL-2.1 | src, no iOS build files found | — / — |
| 224 | [Wolfenstein 3D](https://portlibrary.com/port/wolf3d-ios/) | PC | ECWolf for iOS | sithewok13-dev | [sithewok13-dev/ECWolf](https://github.com/sithewok13-dev/ECWolf) | native-ios-port | none-found | src + iOS build + macOS CI | 15 / — |
| 225 | [Wonderful Everyday: Down the Rabbit-Hole](https://portlibrary.com/port/subahibi-mobile/) | PC | SubaHibi Mobile | arewhyand | [arewhyand/subahibi-mobile-port](https://github.com/arewhyand/subahibi-mobile-port) | engine-reimplementation | GPL-2.0 | src + iOS build files | — / — |
| 226 | [World of Warcraft](https://portlibrary.com/port/inilla/) | PC | iNilla | Martze96 | [Martze96/iNilla](https://github.com/Martze96/iNilla) | engine-reimplementation | Apache-2.0, MIT | src + iOS build + macOS CI | 17 / 17.0 |
| 227 | [WWE SmackDown vs. Raw 2011](https://portlibrary.com/port/wwe-svr11-ios/) | 360 | WWE SvR11 iOS | Ke619 | [Ke619/WWE-SvR11-IOS](https://github.com/Ke619/WWE-SvR11-IOS) | static-recompilation | MIT | CI builder for upstream | 27 (guide) / 17.0 |

⚠ = the repository tracks files that must never be imported here (see the license audit).

## License audit

### Licenses detected across the inspected repositories

| License (from license-file text) | Repositories |
|---|---|
| MIT | 62 |
| GPL-3.0 | 48 |
| none-found | 39 |
| GPL-2.0 | 16 |
| unrecognised-text | 6 |
| BSD-3-Clause | 6 |
| AGPL-3.0 | 6 |
| Sustainable-Use-License | 4 |
| CC0-1.0 | 4 |
| LGPL-2.1 | 2 |
| GPL-3.0, unrecognised-text | 2 |
| Apache-2.0 | 2 |
| LGPL-3.0 | 2 |
| Apache-2.0, MIT | 1 |
| CC-BY-NC, GPL-3.0, unrecognised-text | 1 |
| Unlicense | 1 |
| MIT, unrecognised-text | 1 |
| ISC | 1 |
| MPL-2.0 | 1 |
| GPL-3.0, MIT | 1 |
| GPL-3.0, LGPL-3.0 | 1 |
| BSD-2-Clause | 1 |

`none-found` means no top-level LICENSE/COPYING/UNLICENSE file exists; without one, no redistribution or modification right is granted. `unrecognised-text` means a license file exists but did not match a standard text and needs manual reading.

### Repositories with no license file (39)

[999sian/melee-pc](https://github.com/999sian/melee-pc), [AdrianPol-projects/NotBlood-Chosen](https://github.com/AdrianPol-projects/NotBlood-Chosen), [DevZer0D4Y/MCXONE-iOS](https://github.com/DevZer0D4Y/MCXONE-iOS), [DevZer0D4Y/SegaSuperstarsTennis-iOS](https://github.com/DevZer0D4Y/SegaSuperstarsTennis-iOS), [DevZer0D4Y/Skate2-iOS](https://github.com/DevZer0D4Y/Skate2-iOS), [DevZer0D4Y/SonicGenerations-iOS](https://github.com/DevZer0D4Y/SonicGenerations-iOS), [DevZer0D4Y/UT3-iOS](https://github.com/DevZer0D4Y/UT3-iOS), [DevZer0D4Y/nfsu2-ios](https://github.com/DevZer0D4Y/nfsu2-ios), [Dojutsu/Harmony-of-Despair](https://github.com/Dojutsu/Harmony-of-Despair), [E5N97/Rayman-legends-iOS](https://github.com/E5N97/Rayman-legends-iOS), [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse), [IGVartolu/halo3-ios-port-beta](https://github.com/IGVartolu/halo3-ios-port-beta), [LeoManrique/sm64coopdx-ios](https://github.com/LeoManrique/sm64coopdx-ios), [OTPR26/Ocarina-ReTuned](https://github.com/OTPR26/Ocarina-ReTuned), [PortLibrary/forza-horizon-2-ios](https://github.com/PortLibrary/forza-horizon-2-ios), [PortLibrary/hells-gate-ios](https://github.com/PortLibrary/hells-gate-ios), [SolarCookies/TiP-Recomp](https://github.com/SolarCookies/TiP-Recomp), [Zhes-20/R.E.P.O.E.V.R](https://github.com/Zhes-20/R.E.P.O.E.V.R), [arieco57/bo3-recomp](https://github.com/arieco57/bo3-recomp), [arjunkl/eDukeiOS](https://github.com/arjunkl/eDukeiOS), [arjunyerevan95-dot/OpenMWiOS](https://github.com/arjunyerevan95-dot/OpenMWiOS), [creeper4004/The-Simpsons-Hit-and-Run-iOS](https://github.com/creeper4004/The-Simpsons-Hit-and-Run-iOS), [dedsec-reth0/mafia2-ios](https://github.com/dedsec-reth0/mafia2-ios), [dtentiion/MCLCE-iOS](https://github.com/dtentiion/MCLCE-iOS), [hiperema95-ctrl/edgyios](https://github.com/hiperema95-ctrl/edgyios), [jguardi001001/WhiteRecomp_ios](https://github.com/jguardi001001/WhiteRecomp_ios), [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror), [sithewok13-dev/ECWolf](https://github.com/sithewok13-dev/ECWolf), [sithewok13-dev/Raze-iOS-](https://github.com/sithewok13-dev/Raze-iOS-), [sithewok13-dev/doom3-ios](https://github.com/sithewok13-dev/doom3-ios), [sithewok13-dev/xash3d-fwgs](https://github.com/sithewok13-dev/xash3d-fwgs), [swifteves/JoustDecomp-AltStore](https://github.com/swifteves/JoustDecomp-AltStore), [trishatiqui1224-ai/L4D2_IOS](https://github.com/trishatiqui1224-ai/L4D2_IOS), [trishatiqui1224-ai/dmc4-ios](https://github.com/trishatiqui1224-ai/dmc4-ios), [trishatiqui1224-ai/tekken6-ios](https://github.com/trishatiqui1224-ai/tekken6-ios), [username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon](https://github.com/username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon), [yikalchev/blood-omen-2-ios-port](https://github.com/yikalchev/blood-omen-2-ios-port), [yikalchev/dragon-dogma-ios-port](https://github.com/yikalchev/dragon-dogma-ios-port), [zschwendi/dark-eco](https://github.com/zschwendi/dark-eco)

### Non-OSI or non-commercial terms present in the license file

[OpenD2K/opend2k](https://github.com/OpenD2K/opend2k), [alexbatalov/fallout1-ce](https://github.com/alexbatalov/fallout1-ce), [alexbatalov/fallout2-ce](https://github.com/alexbatalov/fallout2-ce), [chrissotraidis/vaultpad](https://github.com/chrissotraidis/vaultpad), [diasurgical/devilutionX](https://github.com/diasurgical/devilutionX), [kandowontu2/UrbanRecomp](https://github.com/kandowontu2/UrbanRecomp)

Fallout 1/2 CE use the Sustainable Use License; DevilutionX's license file carries additional terms for Blizzard-derived material; OpenD2K's license file also includes CC BY-NC text. These are not plain OSI licenses and need case-by-case review.

### PortLibrary license claims that disagree with the repository

| Listing | PortLibrary states | Repository license file |
|---|---|---|
| Dune 2000 — OpenD2K | GPL-3.0 | CC-BY-NC, GPL-3.0, unrecognised-text |
| God of War — God of War (PS2) iOS Port | GPL-3.0 | unrecognised-text |
| Ion Fury — eDukeiOS (Ion Fury) | GPL-2.0 | none-found |
| Jak and Daxter: The Precursor Legacy — Ottsel | ISC | unrecognised-text |
| Star Wars: Shadows of the Empire — Shadows of the Empire for iOS | MIT (page, upstream SotE-Recomp) | GPL-3.0 |
| The Elder Scrolls III: Morrowind — OpenMW for iOS | GPL-3.0 | none-found |
| Ultimate Mortal Kombat 3 — UMK3 (NativePorts) | MIT (page); note MAME 2003-Plus core is non-commercial licence | MIT |

### Third-party dependencies

45 repositories declare git submodules; 121 contain nested license files (vendored third-party code). The per-repository lists are in `upstream_repositories[*].dependencies` and `license.nested_license_files`. Most static recompilations depend on a recompiler/runtime (ReXGlue SDK, XenonRecomp, N64Recomp/N64ModernRuntime, RT64, PS2Recomp, ps3recomp), MoltenVK, SDL and ImGui, each under its own license.

| Repository | Submodules |
|---|---|
| [DevZer0D4Y/Halo3-iOS](https://github.com/DevZer0D4Y/Halo3-iOS) | hedge-dev/XenonRecomp.git |
| [DevZer0D4Y/MarathonRecompilediOS](https://github.com/DevZer0D4Y/MarathonRecompilediOS) | sonicnext-dev/XenonRecomp.git, redorav/ddspp.git, sonicnext-dev/XenosRecomp.git, Chlumsky/msdf-atlas-gen.git, microsoft/vcpkg, libsdl-org/SDL.git, nothings/stb.git, cameron314/concurrentqueue.git … |
| [DevZer0D4Y/MegaMan64Recompiled-Mobile](https://github.com/DevZer0D4Y/MegaMan64Recompiled-Mobile) | N64Recomp/N64ModernRuntime.git, mikke89/RmlUi.git, ubawurinna/freetype-windows-binaries.git, sammycage/lunasvg.git, rt64/rt64.git, MegaMan64Recomp/MegaMan64Decomp.git, MegaMan64Recomp/MegaMan64RecompSyms.git |
| [DevZer0D4Y/UnleashedRecompilediOS](https://github.com/DevZer0D4Y/UnleashedRecompilediOS) | hedge-dev/XenonRecomp.git, redorav/ddspp.git, squidbus/XenosRecomp.git, hedge-dev/UnleashedRecompResources.git, Chlumsky/msdf-atlas-gen.git, microsoft/vcpkg, libsdl-org/SDL.git, nothings/stb.git … |
| [E5N97/Rayman-legends-iOS](https://github.com/E5N97/Rayman-legends-iOS) | rexglue/rexglue-sdk.git |
| [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | FridiNaTor1/Sly1-safehouse.git |
| [GreenSwampDweller/torchlight-rekindled](https://github.com/GreenSwampDweller/torchlight-rekindled) | OGRECave/ogre.git, OGRECave/particleuniverse.git |
| [JizzyRivers/chupathingyce-ios](https://github.com/JizzyRivers/chupathingyce-ios) | ChupathingyCE/chupathingyce.git |
| [KoreanSeats1/MCLA-4iOS](https://github.com/KoreanSeats1/MCLA-4iOS) | mzzvxm/LARecomp.git, KoreanSeats1/Theft4.git, xenios-jp/XeniOS.git |
| [KoreanSeats1/Theft4](https://github.com/KoreanSeats1/Theft4) | redorav/ddspp.git, ahmed605/SparkIV.git, sonicnext-dev/XenosRecomp.git, NVIDIA/DLSS.git, GPUOpen-LibrariesAndSDKs/FidelityFX-SDK.git, GPUOpen-Effects/FidelityFX-FSR.git, iryoku/smaa.git, XboxDev/extract-xiso.git … |
| [LLCOOLT/paper-cut](https://github.com/LLCOOLT/paper-cut) | encounter/aurora.git |
| [Markos-Th09/UnleashedRecomp-iOS](https://github.com/Markos-Th09/UnleashedRecomp-iOS) | hedge-dev/XenonRecomp.git, redorav/ddspp.git, Markos-Th09/XenosRecomp.git, hedge-dev/UnleashedRecompResources.git, Chlumsky/msdf-atlas-gen.git, microsoft/vcpkg, libsdl-org/SDL.git, nothings/stb.git … |
| [MohinShaikh5689/god-of-war-3-ios](https://github.com/MohinShaikh5689/god-of-war-3-ios) | willfaust/FEX.git, Thealexbarney/LibAtrac9.git, ocornut/imgui.git, Neargye/magic_enum.git, richgel999/miniz.git, GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator.git, Tessil/robin-map.git, KhronosGroup/Vulkan-Headers.git |
| [RadiantDelux/RSDKv3-Decompilation-iOS](https://github.com/RadiantDelux/RSDKv3-Decompilation-iOS) | leethomason/tinyxml2, flathub/shared-modules.git |
| [SlickAmogus/sh1pc](https://github.com/SlickAmogus/sh1pc) | simonlindholm/asm-differ.git, simonlindholm/decomp-permuter, matt-kempster/m2c.git, mkst/maspsx.git, SlickAmogus/PsyCross.git, RetroAchievements/rcheevos.git |
| [SlickAmogus/silenthill-online](https://github.com/SlickAmogus/silenthill-online) | simonlindholm/asm-differ.git, simonlindholm/decomp-permuter, matt-kempster/m2c.git, mkst/maspsx.git, SlickAmogus/PsyCross.git, RetroAchievements/rcheevos.git |
| [TwilitRealm/dusklight](https://github.com/TwilitRealm/dusklight) | encounter/aurora.git, encounter/borealis.git, TwilitRealm/dusklight-randomizer.git, TwilitRealm/dusklight-cosmetics |
| [Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port](https://github.com/Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port) | TGP482/XboxXBERecomp.git |
| [Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS](https://github.com/Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS) | sonicnext-dev/XenonRecomp.git, redorav/ddspp.git, sonicnext-dev/XenosRecomp.git, microsoft/vcpkg, libsdl-org/SDL.git, nothings/stb.git, cameron314/concurrentqueue.git, Neargye/magic_enum.git … |
| [WamWooWam/RSDKv5-Decompilation](https://github.com/WamWooWam/RSDKv5-Decompilation) | leethomason/tinyxml2, nothings/stb |
| [cheviman/outrunners-port](https://github.com/cheviman/outrunners-port) | cheviman/arcade-decomp, cheviman/arcade-lan |
| [cheviman/simpsons-port](https://github.com/cheviman/simpsons-port) | cheviman/arcade-decomp, cheviman/arcade-lan |
| [cheviman/sunset-port](https://github.com/cheviman/sunset-port) | cheviman/arcade-decomp, cheviman/arcade-lan |
| [chrissotraidis/caesarpad](https://github.com/chrissotraidis/caesarpad) | chrissotraidis/augustus.git |
| [chrissotraidis/emeraldtablet](https://github.com/chrissotraidis/emeraldtablet) | dalerank/Akhenaten.git |
| [chrissotraidis/galaxypad](https://github.com/chrissotraidis/galaxypad) | chrissotraidis/ModernGekko.git, chrissotraidis/galaxypad-engine.git |
| [chrissotraidis/vaultpad](https://github.com/chrissotraidis/vaultpad) | chrissotraidis/vaultpad.git |
| [dtentiion/MCLCE-iOS](https://github.com/dtentiion/MCLCE-iOS) | dtentiion/vault-a.git, dtentiion/vault-b.git, marmalade/gameswf.git, KhronosGroup/SPIRV-Cross.git |
| [elliotttate/DKC1Recomp](https://github.com/elliotttate/DKC1Recomp) | elliotttate/snesrecomp.git |
| [evilHazzarD/ReHoMM4](https://github.com/evilHazzarD/ReHoMM4) | GameRecomp/HoMM4Recomp.git |
| [flyngmt/Nookery](https://github.com/flyngmt/Nookery) | encounter/aurora.git, encounter/borealis.git |
| [isledecomp/isle-portable](https://github.com/isledecomp/isle-portable) | foxtacles/libsmacker, mackron/miniaudio |
| [kandowontu2/UrbanRecomp](https://github.com/kandowontu2/UrbanRecomp) | blackerking/snesrecomp.git, RetroPortingToolKit/recomp-ui.git |
| [kandowontu2/starfox-enhanced](https://github.com/kandowontu2/starfox-enhanced) | Sunlitspace542/ultrastarfox.git |
| [linkzenic/2ship2harkinian-Ports](https://github.com/linkzenic/2ship2harkinian-Ports) | linkzenic/libultraship.git, Jameriquiah/OTRExporter.git, linkzenic/ZAPDTR.git |
| [matt-pulsipher/GT4-revisited](https://github.com/matt-pulsipher/GT4-revisited) | matt-pulsipher/GT3-revisited.git |
| [nekodesusan-prog/bloodborne-ios](https://github.com/nekodesusan-prog/bloodborne-ios) | bloodborne-native/bloodborne-runtime.git, bloodborne-native/bloodborne-launcher.git |
| [openblack/openblack](https://github.com/openblack/openblack) | Microsoft/vcpkg.git |
| [sdlpal/sdlpal](https://github.com/sdlpal/sdlpal) | ../googletest, ../SDL.git, ../mingw-std-threads.git, ../scripts.git |
| [sithewok13-dev/ECWolf](https://github.com/sithewok13-dev/ECWolf) | ../sdl.git, ../sdl_mixer-for-ecwolf.git, ../sdl_net.git |
| [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | glennrp/libpng.git, FreeGLUTProject/freeglut.git, Perlmint/glew-cmake.git, madler/zlib.git, ValveSoftware/GameNetworkingSockets.git, protocolbuffers/protobuf.git, icculus/physfs.git, kcat/openal-soft.git … |
| [sithewok13-dev/sote-ios](https://github.com/sithewok13-dev/sote-ios) | N64Recomp/N64Recomp.git, N64Recomp/N64ModernRuntime.git, rt64/rt64.git, libsdl-org/SDL.git, GTTeancum/SotE-Recomp.git |
| [sithewok13-dev/xash3d-fwgs](https://github.com/sithewok13-dev/xash3d-fwgs) | FWGS/mainui_cpp, FWGS/nanogl, FWGS/gl-wes-v2, ptitSeb/gl4es, xiph/opus, FWGS/xash-extras, https://gitlab.com/bzip2/bzip2, FWGS/MultiEmulator … |
| [vcmi/vcmi](https://github.com/vcmi/vcmi) | google/googletest, vcmi/innoextract.git, vcmi/vcmi-dependencies.git, vcmi/discord-presence.git |
| [zschwendi/dark-eco](https://github.com/zschwendi/dark-eco) | zschwendi/jak-pad.git |

### Content blockers — never import

These repositories track IPA files, console executables or similar material in their git tree. They stay link-only and are not suitable as submodules.

| Repository | Flagged paths (sample) |
|---|---|
| [DevZer0D4Y/nfsu2-ios](https://github.com/DevZer0D4Y/nfsu2-ios) | dist/NFSU2-PAL-0.3-unsigned.ipa |
| [IGVartolu/halo3-ios-port-beta](https://github.com/IGVartolu/halo3-ios-port-beta) | Halo3-2.0.0-111.ipa, Halo3-2.0.0-112.ipa, Halo3-2.0.0-125.ipa, Halo3-2.0.0-141.ipa |
| [LNPANDY/NX2Apple](https://github.com/LNPANDY/NX2Apple) | probe-out/DmProbe.ipa |
| [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | Black-SLUS-21376-1609-test.ipa, DownhillRevived-SCUS-97177-20261114-033656-f55bca.ipa, Final-Fantasy-X-SLUS-20312-1.0-1612.ipa, Guitar-Hero-Encore-SLUS-21586-1.0-1612.ipa |
| [trishatiqui1224-ai/dmc4-ios](https://github.com/trishatiqui1224-ai/dmc4-ios) | game/default.xex, xex/dmc4_default.xex |
| [trishatiqui1224-ai/tekken6-ios](https://github.com/trishatiqui1224-ai/tekken6-ios) | xex/tekken6_default.xex |

Repositories whose tree contains many paths that look like recompiler output (possible generated proprietary game code): [andyvand/opentyrian2000](https://github.com/andyvand/opentyrian2000), [dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom](https://github.com/dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom), [DevZer0D4Y/ReCoD4](https://github.com/DevZer0D4Y/ReCoD4), [DevZer0D4Y/TheSimpsonsGame-iOS](https://github.com/DevZer0D4Y/TheSimpsonsGame-iOS), [Dojutsu/Harmony-of-Despair](https://github.com/Dojutsu/Harmony-of-Despair), [Goaisim/Peggle-2-Recomp](https://github.com/Goaisim/Peggle-2-Recomp), [kandowontu2/starfox-enhanced](https://github.com/kandowontu2/starfox-enhanced), [KoreanSeats1/Theft4](https://github.com/KoreanSeats1/Theft4), [matt-pulsipher/GT3-revisited](https://github.com/matt-pulsipher/GT3-revisited), [SubhanHabib/OpenRAC-iOS](https://github.com/SubhanHabib/OpenRAC-iOS), [WiseManChris/MHGURecomp-iOS](https://github.com/WiseManChris/MHGURecomp-iOS). This is a path heuristic and needs manual confirmation.

## Missing or unavailable repositories

| Listing / repository | Developer | Reason |
|---|---|---|
| [Dragon's Dogma: Dark Arisen — Dragon's Dogma DA for iOS](https://portlibrary.com/port/dragons-dogma-dark-arisen/) ([yikalchev/dragon-dogma-ios-port](https://github.com/yikalchev/dragon-dogma-ios-port)) | yikalchev | Linked repository exists but contains no buildable source: no-source-build (no build source in repository) |
| [Forza Horizon 2 — Forza Horizon 2 iOS Alpha 1](https://portlibrary.com/port/forza-horizon-2/) ([PortLibrary/forza-horizon-2-ios](https://github.com/PortLibrary/forza-horizon-2-ios)) | PortLibrary | Patch-only repository; depends on a separate upstream |
| [Guitar Hero Encore: Rocks the '80s — GH Encore 80s (iSolution)](https://portlibrary.com/port/guitar-hero-encore-rocks-the-80s-ps2-ios/) ([royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror)) | iSolution | Linked repository exists but contains no buildable source: no-source-build (prebuilt IPAs only) |
| [Halo 3 — Halo 3 iOS Port](https://portlibrary.com/port/halo-3-ios/) ([IGVartolu/halo3-ios-port-beta](https://github.com/IGVartolu/halo3-ios-port-beta)) | IGVartolu | Linked repository exists but contains no buildable source: no-source-build (prebuilt IPAs only) |
| [Hollow Knight: Silksong — Silksong Launcher](https://portlibrary.com/port/silksong-ios/)  | veave | No source repository linked on the PortLibrary page |
| [Joust — Jaunt](https://portlibrary.com/port/jaunt-joust/) ([swifteves/JoustDecomp-AltStore](https://github.com/swifteves/JoustDecomp-AltStore)) | swifteves | Linked repository exists but contains no buildable source: no-source-build (no build source in repository) |
| [Legacy of Kain: Blood Omen 2 — Blood Omen 2 Native iOS Port](https://portlibrary.com/port/blood-omen-2/) ([yikalchev/blood-omen-2-ios-port](https://github.com/yikalchev/blood-omen-2-ios-port)) | yikalchev | Linked repository exists but contains no buildable source: no-source-build (no build source in repository) |
| [Naruto Shippuden: Ultimate Ninja 5 — Naruto UN5 (iSolution)](https://portlibrary.com/port/naruto-ultimate-ninja-5-ps2-ios/) ([royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror)) | iSolution | Linked repository exists but contains no buildable source: no-source-build (prebuilt IPAs only) |
| [Need for Speed: Most Wanted (PS2 Edition) — NFS MW PS2 (iSolution)](https://portlibrary.com/port/need-for-speed-most-wanted-ps2-ios/) ([royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror)) | iSolution | Linked repository exists but contains no buildable source: no-source-build (prebuilt IPAs only) |
| [Prototype — Prototype iOS](https://portlibrary.com/port/prototype-ios/)  | hyc1743 | No source repository linked on the PortLibrary page |
| [R.E.P.O. — R.E.P.O. Mobile](https://portlibrary.com/port/repo-mobile-ios/) ([Zhes-20/R.E.P.O.E.V.R](https://github.com/Zhes-20/R.E.P.O.E.V.R)) | Zhes-20 | Linked repository exists but contains no buildable source: no-source-build (no build source in repository) |
| [The Elder Scrolls III: Morrowind — OpenMW for iOS](https://portlibrary.com/port/openmw-ios/) ([arjunyerevan95-dot/OpenMWiOS](https://github.com/arjunyerevan95-dot/OpenMWiOS)) | arjunyerevan95-dot | Linked repository exists but contains no buildable source: no-source-build (no build source in repository) |
| `actionquake2/aq2-tng` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by rebelancap/q2repro-ios |
| `heyjoeway/rsdkv5-decompilation` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by WamWooWam/RSDKv5-Decompilation |
| `ke619/wwe-svr2011-ios` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by Ke619/WWE-SvR11-IOS |
| `leandrodettmer/mc3-web` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by dea7hsmiless/Midnight-Club-3-ReDUB |
| `nextendonetwork/prelude-nextendo` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by c0co10/mush8 |
| `nicktendonick/dkc2recomp` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by elliotttate/DKC1Recomp |
| `nullobsi/hashlink` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by RandomityGuy/MBHaxe |
| `player124413/sonic-generations-recomp-android-and-pc-edition` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by DevZer0D4Y/SonicGenerations-iOS |
| `portingpete/skate3-recomp` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by andrewnakas/skate3-ios-setup |
| `radiantdelux/rsdkv3-ios` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by RadiantDelux/RSDKv3-Decompilation-iOS |
| `skullernet/q2pro` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by rebelancap/q2repro-ios |
| `swagsoftware/kisakcod` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by DevZer0D4Y/ReCoD4 |
| `thealexbarney/libhac` | — | Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed); referenced by LNPANDY/NX2Apple |

## Projects suitable for future iOS adaptation work

Screened automatically, then grouped. Criteria: full source tree in the repository; top-level license is OSI-approved only; no IPA, console-executable, ROM, key or game-archive paths tracked (including ones needing review); no large set of recompiler-output paths; iOS build files present; commit activity since 2026-06-01. Passing the screen does **not** mean the iOS build was reproduced or the game works; it means the project is a reasonable candidate for review, link tracking, and (after maintainer review) a possible submodule.

### engine-reimplementation (26)

| Repository | Game | Platform | License |
|---|---|---|---|
| [arewhyand/subahibi-mobile-port](https://github.com/arewhyand/subahibi-mobile-port) | Wonderful Everyday: Down the Rabbit-Hole | PC | GPL-2.0 |
| [bryanthaboi/gen1recomp](https://github.com/bryanthaboi/gen1recomp) | Pokemon Red, Blue & Yellow | GB | GPL-3.0 |
| [chrissotraidis/OpenTTDPad](https://github.com/chrissotraidis/OpenTTDPad) | Transport Tycoon Deluxe | PC | GPL-2.0 |
| [chrissotraidis/peonpad](https://github.com/chrissotraidis/peonpad) | Warcraft II: Tides of Darkness | PC | GPL-2.0 |
| [DuIslingr/CR1-U](https://github.com/DuIslingr/CR1-U) | Chaos Rings | VITA | GPL-2.0 |
| [DuIslingr/CR2-U](https://github.com/DuIslingr/CR2-U) | Chaos Rings II | VITA | GPL-2.0 |
| [DuIslingr/CR3-U](https://github.com/DuIslingr/CR3-U) | Chaos Rings III | VITA | GPL-2.0 |
| [DuIslingr/CRO-U](https://github.com/DuIslingr/CRO-U) | Chaos Rings Omega | VITA | GPL-2.0 |
| [GreenSwampDweller/torchlight-rekindled](https://github.com/GreenSwampDweller/torchlight-rekindled) | Torchlight | PC | GPL-3.0 |
| [Jotspot/horizon-ios](https://github.com/Jotspot/horizon-ios) | Minecraft: Java Edition | PC | MIT |
| [Kelly-Inc/horizon-ios](https://github.com/Kelly-Inc/horizon-ios) | Minecraft: Java Edition | PC | LGPL-3.0 |
| [Martze96/iNilla](https://github.com/Martze96/iNilla) | World of Warcraft | PC | Apache-2.0, MIT |
| [n0madic/KopruluSector](https://github.com/n0madic/KopruluSector) | StarCraft | PC | MIT |
| [openblack/openblack](https://github.com/openblack/openblack) | Black & White | PC | GPL-3.0 |
| [OpenLF2/OpenLF2](https://github.com/OpenLF2/OpenLF2) | Little Fighter 2 | PC | MIT |
| [RandomityGuy/MBHaxe](https://github.com/RandomityGuy/MBHaxe) | Marble Blast Gold, Platinum & Ultra | PC | MIT |
| [scummvm/scummvm](https://github.com/scummvm/scummvm) | ScummVM | PC | GPL-3.0 |
| [sdlpal/sdlpal](https://github.com/sdlpal/sdlpal) | The Legend of Sword and Fairy | PC | GPL-3.0 |
| [shopifygav222/horizon-pocket-edition-ios](https://github.com/shopifygav222/horizon-pocket-edition-ios) | Minecraft: Java Edition | PC | MIT |
| [Sparkkilyy/horizon-ios](https://github.com/Sparkkilyy/horizon-ios) | Minecraft: Java Edition | PC | MIT |
| [vcmi/vcmi](https://github.com/vcmi/vcmi) | Heroes of Might and Magic III | PC | GPL-2.0 |
| [vVKamiVv/Open-Catbox-Project](https://github.com/vVKamiVv/Open-Catbox-Project) | Umineko: The Symphony of Catbox and Dreams | NSW | MPL-2.0 |
| [wszqkzqk/PvZ-Portable](https://github.com/wszqkzqk/PvZ-Portable) | Plants vs. Zombies | PC | GPL-3.0, LGPL-3.0 |
| [xesf/aitd](https://github.com/xesf/aitd) | Alone in the Dark | PC | GPL-3.0 |
| [xesf/ignition](https://github.com/xesf/ignition) | Ignition | PC | GPL-3.0 |
| [XProger/OpenLara](https://github.com/XProger/OpenLara) | Tomb Raider | PS1 | BSD-2-Clause |

### decompilation (17)

| Repository | Game | Platform | License |
|---|---|---|---|
| [cheviman/outrunners-port](https://github.com/cheviman/outrunners-port) | OutRunners | SEGA | BSD-3-Clause |
| [cheviman/simpsons-port](https://github.com/cheviman/simpsons-port) | The Simpsons Arcade Game | ARC | BSD-3-Clause |
| [cheviman/sunset-port](https://github.com/cheviman/sunset-port) | Sunset Riders | ARC | BSD-3-Clause |
| [chrissotraidis/ctrpad](https://github.com/chrissotraidis/ctrpad) | Crash Team Racing | PS1 | GPL-3.0 |
| [chrissotraidis/galaxypad](https://github.com/chrissotraidis/galaxypad) | Super Mario Galaxy | Wii | GPL-3.0 |
| [isledecomp/isle-portable](https://github.com/isledecomp/isle-portable) | LEGO Island | PC | LGPL-3.0 |
| [Keyaku/OpenGroove](https://github.com/Keyaku/OpenGroove) | Bust a Groove | PS1 | GPL-3.0 |
| [matt-pulsipher/GT4-revisited](https://github.com/matt-pulsipher/GT4-revisited) | Gran Turismo 4 | PS2 | MIT |
| [nathanialf/ico-pc](https://github.com/nathanialf/ico-pc) | ICO | PS2 | MIT |
| [NicholasDominici/halo-ce-ios](https://github.com/NicholasDominici/halo-ce-ios) | Halo: Combat Evolved | XBOX | AGPL-3.0 |
| [Project-Holon/eidos](https://github.com/Project-Holon/eidos) | Pokemon Black and White | DS | MIT |
| [rebelancap/Project-Midas-ios](https://github.com/rebelancap/Project-Midas-ios) | GoldenEye 007 (N64 Edition) | N64 | MIT |
| [ribeirogustav/downhill-revived-ios](https://github.com/ribeirogustav/downhill-revived-ios) | Downhill Domination | PS2 | GPL-3.0 |
| [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | Star Wars Jedi Knight: Dark Forces II | PC | ISC |
| [skuza-oss/downhill-revived](https://github.com/skuza-oss/downhill-revived) | Downhill Domination | PS2 | GPL-3.0 |
| [SlickAmogus/sh1pc](https://github.com/SlickAmogus/sh1pc) | Silent Hill | PS1 | GPL-3.0 |
| [SlickAmogus/silenthill-online](https://github.com/SlickAmogus/silenthill-online) | Silent Hill | PS1 | GPL-3.0 |

### native-ios-port (5)

| Repository | Game | Platform | License |
|---|---|---|---|
| [chrissotraidis/ratouch](https://github.com/chrissotraidis/ratouch) | Command & Conquer: Red Alert | PC | GPL-3.0 |
| [ppy/osu](https://github.com/ppy/osu) | osu! | PC | MIT |
| [sithewok13-dev/SeriousSamClassic](https://github.com/sithewok13-dev/SeriousSamClassic) | Serious Sam: The First & Second Encounter | PC | GPL-2.0 |
| [sithewok13-dev/UZDoom](https://github.com/sithewok13-dev/UZDoom) | Doom & Doom II | PC | GPL-3.0 |
| [SnailBBQ/Halo-CE-IOS](https://github.com/SnailBBQ/Halo-CE-IOS) | Halo: Combat Evolved | XBOX | AGPL-3.0 |

### static-recompilation (29)

| Repository | Game | Platform | License |
|---|---|---|---|
| [andrewnakas/gtav-recomp](https://github.com/andrewnakas/gtav-recomp) | Grand Theft Auto V | 360 | GPL-3.0 |
| [bep1s69/nfsmw-ios](https://github.com/bep1s69/nfsmw-ios) | Need for Speed: Most Wanted (Xbox 360 Edition) | 360 | GPL-3.0 |
| [cerroverb/MHGURecomp-iOS](https://github.com/cerroverb/MHGURecomp-iOS) | Monster Hunter Generations Ultimate | NSW | MIT |
| [chrissotraidis/bluewake](https://github.com/chrissotraidis/bluewake) | The Legend of Zelda: The Wind Waker | GC | GPL-3.0 |
| [d2r-mobile/d2r-mobile](https://github.com/d2r-mobile/d2r-mobile) | Diablo II: Resurrected | NSW | MIT |
| [DevZer0D4Y/Berserk-iOS](https://github.com/DevZer0D4Y/Berserk-iOS) | Berserk: Millennium Falcon Hen Seima Senki no Sho | PS2 | MIT |
| [DevZer0D4Y/Halo3-iOS](https://github.com/DevZer0D4Y/Halo3-iOS) | Halo 3 | 360 | MIT |
| [DevZer0D4Y/inFAMOUS2-iOS](https://github.com/DevZer0D4Y/inFAMOUS2-iOS) | inFAMOUS 2 | PS3 | MIT |
| [DevZer0D4Y/MarathonRecompilediOS](https://github.com/DevZer0D4Y/MarathonRecompilediOS) | Sonic the Hedgehog 2006 | 360 | GPL-3.0 |
| [DevZer0D4Y/MinecraftStoryMode-iOS](https://github.com/DevZer0D4Y/MinecraftStoryMode-iOS) | Minecraft: Story Mode | NSW | MIT |
| [DevZer0D4Y/P4G-iOS](https://github.com/DevZer0D4Y/P4G-iOS) | Persona 4 Golden | NSW | MIT |
| [DevZer0D4Y/SonicFreeRiders-iOS](https://github.com/DevZer0D4Y/SonicFreeRiders-iOS) | Sonic Free Riders | 360 | GPL-3.0 |
| [DevZer0D4Y/UnleashedRecompilediOS](https://github.com/DevZer0D4Y/UnleashedRecompilediOS) | Sonic Unleashed | 360 | GPL-3.0 |
| [elliotttate/DKC1Recomp](https://github.com/elliotttate/DKC1Recomp) | Donkey Kong Country | SNES | MIT |
| [ff-on-anything/xi-on-anything](https://github.com/ff-on-anything/xi-on-anything) | Final Fantasy XI | PC | MIT |
| [jimbon25/Black-iOS](https://github.com/jimbon25/Black-iOS) | Black (Xbox Edition) | XBOX | MIT |
| [kandowontu2/UrbanRecomp](https://github.com/kandowontu2/UrbanRecomp) | SimCity | SNES | MIT |
| [Ke619/LamaCelata2-iOS](https://github.com/Ke619/LamaCelata2-iOS) | Assassin's Creed II | — | GPL-2.0 |
| [livmaster-dev/HommaRe-public](https://github.com/livmaster-dev/HommaRe-public) | Heroes of Might and Magic V | PC | MIT |
| [LoveRecompWithAI/bf3-pocket](https://github.com/LoveRecompWithAI/bf3-pocket) | Battlefield 3 | 360 | GPL-3.0 |
| [Markos-Th09/UnleashedRecomp-iOS](https://github.com/Markos-Th09/UnleashedRecomp-iOS) | Sonic Unleashed | 360 | GPL-3.0 |
| [Prams43/Midnight3Metal](https://github.com/Prams43/Midnight3Metal) | Midnight Club 3: DUB Edition Remix | XBOX | GPL-3.0 |
| [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | Black (PS2 Edition) | PS2 | MIT |
| [SpeedBreakerProject/speedbreaker](https://github.com/SpeedBreakerProject/speedbreaker) | Need for Speed: Most Wanted (Xbox 360 Edition) | 360 | GPL-3.0 |
| [SpeedBreakerProject/speedbreaker-carbon](https://github.com/SpeedBreakerProject/speedbreaker-carbon) | Need for Speed: Carbon | 360 | GPL-3.0 |
| [Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS](https://github.com/Wahadinho/iTheft-Auto---Native-Metal-Port-of-Grand-Theft-Auto-IV-for-iOS) | Grand Theft Auto IV | 360 | GPL-3.0, MIT |
| [wahadinho/scda-xberecomp-iosport](https://github.com/wahadinho/scda-xberecomp-iosport) | Tom Clancy's Splinter Cell: Double Agent | XBOX | MIT |
| [YuutaTsubasa/ChaotixRecompiled](https://github.com/YuutaTsubasa/ChaotixRecompiled) | Knuckles' Chaotix | 32X | MIT |
| [YuutaTsubasa/Free-Riders-Recompiled](https://github.com/YuutaTsubasa/Free-Riders-Recompiled) | Sonic Free Riders | 360 | GPL-3.0 |

### compatibility-runtime (12)

| Repository | Game | Platform | License |
|---|---|---|---|
| [c0co10/mush8](https://github.com/c0co10/mush8) | Mario Kart 8 Deluxe | NSW | GPL-3.0 |
| [chrissotraidis/utp](https://github.com/chrissotraidis/utp) | Unreal Tournament | PC | MIT |
| [DevZer0D4Y/JoJoASBR-iOS](https://github.com/DevZer0D4Y/JoJoASBR-iOS) | JoJo's Bizarre Adventure: All-Star Battle R | NSW | MIT |
| [DevZer0D4Y/klk-ios](https://github.com/DevZer0D4Y/klk-ios) | Kill la Kill -IF- | NSW | MIT |
| [huajiaoshu520/acnh-mobile](https://github.com/huajiaoshu520/acnh-mobile) | Animal Crossing: New Horizons | NSW | MIT |
| [MohinShaikh5689/god-of-war-3-ios](https://github.com/MohinShaikh5689/god-of-war-3-ios) | God of War III Remastered | PS4 | GPL-3.0 |
| [NicholasDominici/super-mario-odyssey-ios](https://github.com/NicholasDominici/super-mario-odyssey-ios) | Super Mario Odyssey | NSW | MIT |
| [Salzanoo/Pocketorio](https://github.com/Salzanoo/Pocketorio) | Factorio | PC | MIT |
| [shelbyklein/earthbound-duo](https://github.com/shelbyklein/earthbound-duo) | EarthBound | SNES | MIT |
| [u4pak/smo-ios](https://github.com/u4pak/smo-ios) | Super Mario Odyssey | NSW | MIT |
| [vecStardo/VA-11_ns2ios](https://github.com/vecStardo/VA-11_ns2ios) | VA-11 HALL-A: Cyberpunk Bartender Action | NSW | MIT |
| [yunzhe2763991572-byte/rhythm-heaven-ios-shell](https://github.com/yunzhe2763991572-byte/rhythm-heaven-ios-shell) | Rhythm Heaven Groove | NSW | MIT |

Xbox 360 static recompilations in the list above follow the same ReXGlue/XenonRecomp pattern as this repository's `Games/` imports, but each still needs the user's own disc and locally generated code; nothing generated from game binaries may be committed here.

## Integration decision

- Every PortLibrary entry is recorded as `link-only` in `catalog/ports.json`.
- No git submodules were added. A submodule pins and redistributes a pointer to third-party code inside this repository's checkout; it was only to be used where redistribution and maintenance requirements are satisfied. Those requirements were not met in this pass because no upstream iOS build was reproduced, licenses were detected heuristically, and maintainer review of each candidate has not happened.
- Repositories in *Content blockers* must not become submodules under any circumstances.
- The existing Xbox 360 `Games/` projects, `README.md` tables and the `sync-upstream` workflow were not changed.

## Method and limitations

- Library index and every /port/<slug>/ page read through a web fetch service (direct shell access to portlibrary.com was blocked).
- Page fields were extracted by a summarising fetch model; developer claims are recorded as stated and may contain extraction errors.
- Each linked GitHub repository was checked with git ls-remote and a blob-less shallow clone; LICENSE/README/.gitmodules and selected build files were read as text via raw.githubusercontent.com.
- No upstream code was built or executed. No game data, IPA, ROM, disc image, key or certificate was downloaded or imported.
- GitHub REST API (releases, fork parents, repository license metadata) was not reachable from the audit environment; git tags are used as a release proxy.
- independently_verified is false for every entry: nothing was built or run on an iOS device.
- License detection matches license-file text heuristically; dual-licensed or custom terms need human review.
- content_risk flags are path heuristics, not a content inspection.
- PortLibrary pages were read through a summarising fetch model. Fields such as version, minimum iOS and tested devices may contain extraction errors; each listing URL is recorded so any field can be re-checked against the page.
- Releases: the GitHub API was blocked, so GitHub Releases (and attached IPAs) were not enumerated; `git_tag_count` is recorded instead.
- Original-upstream links come from README wording such as "fork of" or "based on" and were confirmed to exist with `git ls-remote`; the GitHub fork relationship itself was not verified.
