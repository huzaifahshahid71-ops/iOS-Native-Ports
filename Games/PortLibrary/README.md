# PortLibrary games (link-only)

One folder per [PortLibrary](https://portlibrary.com/library/) listing (205 games), grouped by original platform. Each folder holds a `README.md` and a `port.json` record pointing to the upstream repositories.

Each folder holds a **copy of its upstream repositories' code** at the audited commit (repositories used by several games live in `_shared/`), with an `UPSTREAM.md` naming the source and commit. Excluded from every copy: game data, IPAs, ROMs, disc images, console executables, keys, certificates, apparent recompiler output generated from game binaries, files over 45 MB, git submodules. The 6 repositories that track IPAs or console executables are not copied. Per-repository counts: `reports/portlibrary-vendoring-2026-12-15.json`. **Licensing:** 34 copied repositories have no license file, so their authors granted no redistribution right; every copy keeps its upstream license files and each upstream's own terms apply.

These folders are separate from the Xbox 360 imports in `Games/` and are not touched by the `sync-upstream` workflow.

## 3DS (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [The Legend of Zelda: Ocarina of Time 3D](3DS/ocarina-retuned/) | [OTPR26/Ocarina-ReTuned](https://github.com/OTPR26/Ocarina-ReTuned) | static-recompilation |  |

## Arcade (6)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Joust](Arcade/jaunt-joust/) | [swifteves/JoustDecomp-AltStore](https://github.com/swifteves/JoustDecomp-AltStore) | decompilation |  |
| [NBA Showtime: NBA on NBC](Arcade/nba-showtime-ios/) | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime |  |
| [Sunset Riders](Arcade/sunset-riders-port/) | [cheviman/sunset-port](https://github.com/cheviman/sunset-port) | decompilation |  |
| [Super Street Fighter II Turbo](Arcade/ssf2t-ios/) | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime |  |
| [The Simpsons Arcade Game](Arcade/simpsons-arcade-port/) | [cheviman/simpsons-port](https://github.com/cheviman/simpsons-port) | decompilation |  |
| [Ultimate Mortal Kombat 3](Arcade/umk3-ios/) | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime |  |

## DS (2)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Pokemon Black and White](DS/eidos/) | [Project-Holon/eidos](https://github.com/Project-Holon/eidos) | decompilation |  |
| [Pokemon Mystery Dungeon: Explorers of Sky](DS/sky-recompiled/) | [DarthMDev/pmd-sky-recomp](https://github.com/DarthMDev/pmd-sky-recomp) | static-recompilation |  |

## Dreamcast (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Tony Hawk's Pro Skater 2](Dreamcast/thps2-ios/) | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime |  |

## GameBoy (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Pokemon Red, Blue & Yellow](GameBoy/gen1recomp/) | [bryanthaboi/gen1recomp](https://github.com/bryanthaboi/gen1recomp) | engine-reimplementation |  |

## GameBoyAdvance (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Apotris](GameBoyAdvance/apotris-ios/) | [rebelancap/apotris-ios](https://github.com/rebelancap/apotris-ios) | native-ios-port |  |

## GameBoyColor (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Pokemon Gold, Silver & Crystal](GameBoyColor/gen2recomped/) | [UNDERdecoded/Gen2Recomped](https://github.com/UNDERdecoded/Gen2Recomped) | engine-reimplementation |  |

## GameCube (7)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Animal Crossing](GameCube/nookery/) | [flyngmt/Nookery](https://github.com/flyngmt/Nookery) | decompilation |  |
| [Paper Mario: The Thousand-Year Door](GameCube/paper-cut/) | [LLCOOLT/paper-cut](https://github.com/LLCOOLT/paper-cut) | decompilation |  |
| [Resident Evil 4](GameCube/nightjar-re4/) | [st4rwhx/Resident-Evil-4-Native-Port](https://github.com/st4rwhx/Resident-Evil-4-Native-Port) | decompilation |  |
| [Super Mario Strikers](GameCube/ballpad/) | [chrissotraidis/ballpad](https://github.com/chrissotraidis/ballpad) | decompilation |  |
| [Super Smash Bros. Melee](GameCube/melee-pc/) | [999sian/melee-pc](https://github.com/999sian/melee-pc) | decompilation |  |
| [The Legend of Zelda: The Wind Waker](GameCube/bluewake/) | [chrissotraidis/bluewake](https://github.com/chrissotraidis/bluewake) | static-recompilation |  |
| [The Legend of Zelda: Twilight Princess](GameCube/dusklight/) | [TwilitRealm/dusklight](https://github.com/TwilitRealm/dusklight) | decompilation |  |

## N64 (12)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Banjo-Kazooie](N64/lighthouse-ios/) | [rebelancap/Lighthouse-ios](https://github.com/rebelancap/Lighthouse-ios) | decompilation |  |
| [GoldenEye 007 (N64 Edition)](N64/project-midas-ios/) | [rebelancap/Project-Midas-ios](https://github.com/rebelancap/Project-Midas-ios) | decompilation |  |
| [Mario Kart 64](N64/spaghettikart-ios/) | [rebelancap/SpaghettiKart-ios](https://github.com/rebelancap/SpaghettiKart-ios) | decompilation |  |
| [Mega Man 64](N64/megaman64-recompiled-mobile/) | [DevZer0D4Y/MegaMan64Recompiled-Mobile](https://github.com/DevZer0D4Y/MegaMan64Recompiled-Mobile) | static-recompilation |  |
| [Paper Mario](N64/paperboat-ios/) | [rebelancap/PaperBoat-ios](https://github.com/rebelancap/PaperBoat-ios) | decompilation |  |
| [Perfect Dark](N64/perfect-dark-ios/) | [rebelancap/perfect-dark-ios](https://github.com/rebelancap/perfect-dark-ios) | decompilation |  |
| [Pokemon Stadium](N64/annepad/) | [chrissotraidis/annepad](https://github.com/chrissotraidis/annepad) | static-recompilation |  |
| [Star Fox 64](N64/starship-ios/) | [rebelancap/Starship-ios](https://github.com/rebelancap/Starship-ios) | decompilation |  |
| [Star Wars: Shadows of the Empire](N64/sote-ios/) | [sithewok13-dev/sote-ios](https://github.com/sithewok13-dev/sote-ios) | static-recompilation |  |
| [Super Mario 64](N64/ghostship-ios/) | [rebelancap/Ghostship-ios](https://github.com/rebelancap/Ghostship-ios) +1 | decompilation |  |
| [The Legend of Zelda: Majora's Mask](N64/2ship2harkinian-ios/) | [rebelancap/2ship2harkinian-ios](https://github.com/rebelancap/2ship2harkinian-ios) +1 | decompilation |  |
| [The Legend of Zelda: Ocarina of Time](N64/shipwright-ios/) | [rebelancap/Shipwright-ios](https://github.com/rebelancap/Shipwright-ios) | decompilation |  |

## Other (2)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Assassin's Creed II](Other/ac2-ios/) | [Ke619/LamaCelata2-iOS](https://github.com/Ke619/LamaCelata2-iOS) | static-recompilation |  |
| [Minecraft: Legacy Console Edition](Other/mclce-ios/) | [dtentiion/MCLCE-iOS](https://github.com/dtentiion/MCLCE-iOS) | native-ios-port |  |

## PC (59)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Alone in the Dark](PC/aitd-ios/) | [xesf/aitd](https://github.com/xesf/aitd) | engine-reimplementation |  |
| [Black & White](PC/openblack/) | [openblack/openblack](https://github.com/openblack/openblack) | engine-reimplementation |  |
| [Blood](PC/notblood-chosen/) | [AdrianPol-projects/NotBlood-Chosen](https://github.com/AdrianPol-projects/NotBlood-Chosen) | native-ios-port |  |
| [Caesar III](PC/caesarpad/) | [chrissotraidis/caesarpad](https://github.com/chrissotraidis/caesarpad) | engine-reimplementation |  |
| [Call of Duty 4: Modern Warfare](PC/recod4/) | [DevZer0D4Y/ReCoD4](https://github.com/DevZer0D4Y/ReCoD4) | native-ios-port |  |
| [Command & Conquer: Red Alert](PC/ratouch/) | [chrissotraidis/ratouch](https://github.com/chrissotraidis/ratouch) | native-ios-port |  |
| [Diablo](PC/devilutionx/) | [diasurgical/devilutionX](https://github.com/diasurgical/devilutionX) | decompilation |  |
| [Doom & Doom II](PC/uzdoom-ios/) | [sithewok13-dev/UZDoom](https://github.com/sithewok13-dev/UZDoom) +1 | native-ios-port |  |
| [Doom 3](PC/doom3-ios/) | [sithewok13-dev/doom3-ios](https://github.com/sithewok13-dev/doom3-ios) | native-ios-port |  |
| [Duke Nukem 3D](PC/raze-ios/) | [sithewok13-dev/Raze-iOS-](https://github.com/sithewok13-dev/Raze-iOS-) +1 | native-ios-port |  |
| [Dune 2000](PC/opend2k/) | [OpenD2K/opend2k](https://github.com/OpenD2K/opend2k) | engine-reimplementation |  |
| [Factorio](PC/pocketorio/) | [Salzanoo/Pocketorio](https://github.com/Salzanoo/Pocketorio) | compatibility-runtime |  |
| [Fallout](PC/fallout-ce/) | [alexbatalov/fallout1-ce](https://github.com/alexbatalov/fallout1-ce) | decompilation |  |
| [Fallout 2](PC/fallout2-ce/) | [alexbatalov/fallout2-ce](https://github.com/alexbatalov/fallout2-ce) +1 | decompilation |  |
| [Final Fantasy XI](PC/xi-on-anything/) | [ff-on-anything/xi-on-anything](https://github.com/ff-on-anything/xi-on-anything) | static-recompilation |  |
| [Final Fantasy XIII](PC/whiterecomp-ios/) | [jguardi001001/WhiteRecomp_ios](https://github.com/jguardi001001/WhiteRecomp_ios) | static-recompilation |  |
| [Friday Night Funkin'](PC/funkin-ios/) | [hadobedo/FunkiniOS](https://github.com/hadobedo/FunkiniOS) | native-ios-port |  |
| [Grand Theft Auto 2](PC/theftpad/) | [chrissotraidis/theftpad](https://github.com/chrissotraidis/theftpad) | decompilation |  |
| [Half-Life](PC/xash3d-ios/) | [sithewok13-dev/xash3d-fwgs](https://github.com/sithewok13-dev/xash3d-fwgs) | engine-reimplementation |  |
| [Heroes of Might and Magic III](PC/vcmi/) | [vcmi/vcmi](https://github.com/vcmi/vcmi) | engine-reimplementation |  |
| [Heroes of Might and Magic IV](PC/rehomm4/) | [evilHazzarD/ReHoMM4](https://github.com/evilHazzarD/ReHoMM4) | decompilation |  |
| [Heroes of Might and Magic V](PC/hommare/) | [livmaster-dev/HommaRe-public](https://github.com/livmaster-dev/HommaRe-public) | static-recompilation |  |
| [Hitman: Blood Money](PC/hitman-blood-money-ios/) | [RobiasTheTieper/open-blood-money](https://github.com/RobiasTheTieper/open-blood-money) | decompilation |  |
| [Ignition](PC/ignition-ios/) | [xesf/ignition](https://github.com/xesf/ignition) | engine-reimplementation |  |
| [Ion Fury](PC/ion-fury-ios/) | [arjunkl/eDukeiOS](https://github.com/arjunkl/eDukeiOS) | native-ios-port |  |
| [LEGO Island](PC/isle-portable/) | [isledecomp/isle-portable](https://github.com/isledecomp/isle-portable) | decompilation |  |
| [Little Fighter 2](PC/openlf2/) | [OpenLF2/OpenLF2](https://github.com/OpenLF2/OpenLF2) | engine-reimplementation |  |
| [Luanti](PC/luanti-ios/) | [DancinCookie71/Luanti-iOS-Port](https://github.com/DancinCookie71/Luanti-iOS-Port) | native-ios-port |  |
| [Mafia II](PC/mafia2-ios/) | [dedsec-reth0/mafia2-ios](https://github.com/dedsec-reth0/mafia2-ios) | static-recompilation |  |
| [Marble Blast Gold, Platinum & Ultra](PC/mbhaxe/) | [RandomityGuy/MBHaxe](https://github.com/RandomityGuy/MBHaxe) | engine-reimplementation |  |
| [Mindustry](PC/mindustry-ios/) | [FiresonZ/mindustry-ios-builder](https://github.com/FiresonZ/mindustry-ios-builder) | native-ios-port |  |
| [Minecraft: Java Edition](PC/horizon-ios/) | [Jotspot/horizon-ios](https://github.com/Jotspot/horizon-ios) +3 | engine-reimplementation |  |
| [osu!](PC/osu-lazer-ios/) | [ppy/osu](https://github.com/ppy/osu) | native-ios-port |  |
| [Pharaoh + Cleopatra](PC/emerald-tablet/) | [chrissotraidis/emeraldtablet](https://github.com/chrissotraidis/emeraldtablet) | engine-reimplementation |  |
| [Plants vs. Zombies](PC/pvz-portable-ios/) | [wszqkzqk/PvZ-Portable](https://github.com/wszqkzqk/PvZ-Portable) | engine-reimplementation |  |
| [Quake](PC/vkquake-ios/) | [rebelancap/vkQuake-ios](https://github.com/rebelancap/vkQuake-ios) | native-ios-port |  |
| [Quake 4](PC/openq4-ios/) | [rebelancap/openQ4-ios](https://github.com/rebelancap/openQ4-ios) | native-ios-port |  |
| [Quake II](PC/q2repro-ios/) | [rebelancap/q2repro-ios](https://github.com/rebelancap/q2repro-ios) | native-ios-port |  |
| [Quake III Arena](PC/quake3e-ios/) | [rebelancap/quake3e-ios](https://github.com/rebelancap/quake3e-ios) | native-ios-port |  |
| [R.E.P.O.](PC/repo-mobile-ios/) | [Zhes-20/R.E.P.O.E.V.R](https://github.com/Zhes-20/R.E.P.O.E.V.R) | experimental-proof-of-concept |  |
| [Rigs of Rods](PC/rigs-of-rods-ios/) | [wayl-t/Rigs-of-Rods-for-iOS](https://github.com/wayl-t/Rigs-of-Rods-for-iOS) | native-ios-port |  |
| [ScummVM](PC/scummvm/) | [scummvm/scummvm](https://github.com/scummvm/scummvm) | engine-reimplementation |  |
| [Serious Sam: The First & Second Encounter](PC/serious-sam-classic-ios/) | [sithewok13-dev/SeriousSamClassic](https://github.com/sithewok13-dev/SeriousSamClassic) | native-ios-port |  |
| [Star Wars Jedi Knight: Dark Forces II](PC/openjkdf2-ios/) | [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | decompilation |  |
| [Star Wars Jedi Knight: Mysteries of the Sith](PC/openjkdf2-mots-ios/) | [sithewok13-dev/OpenJKDF2-iOS](https://github.com/sithewok13-dev/OpenJKDF2-iOS) | decompilation |  |
| [StarCraft](PC/koprulu-sector/) | [n0madic/KopruluSector](https://github.com/n0madic/KopruluSector) | engine-reimplementation |  |
| [The Elder Scrolls II: Daggerfall](PC/daggerpad/) | [chrissotraidis/daggerpad](https://github.com/chrissotraidis/daggerpad) | engine-reimplementation |  |
| [The Elder Scrolls III: Morrowind](PC/openmw-ios/) | [arjunyerevan95-dot/OpenMWiOS](https://github.com/arjunyerevan95-dot/OpenMWiOS) | experimental-proof-of-concept |  |
| [The Legend of Sword and Fairy](PC/sdlpal/) | [sdlpal/sdlpal](https://github.com/sdlpal/sdlpal) | engine-reimplementation |  |
| [The Simpsons: Hit & Run](PC/simpsons-hit-and-run-ios/) | [creeper4004/The-Simpsons-Hit-and-Run-iOS](https://github.com/creeper4004/The-Simpsons-Hit-and-Run-iOS) | native-ios-port |  |
| [Torchlight](PC/torchlight-rekindled/) | [GreenSwampDweller/torchlight-rekindled](https://github.com/GreenSwampDweller/torchlight-rekindled) | engine-reimplementation |  |
| [Transport Tycoon Deluxe](PC/openttd/) | [chrissotraidis/OpenTTDPad](https://github.com/chrissotraidis/OpenTTDPad) | engine-reimplementation |  |
| [Tyrian 2000](PC/opentyrian2000/) | [andyvand/opentyrian2000](https://github.com/andyvand/opentyrian2000) | engine-reimplementation |  |
| [Unreal Tournament](PC/utp/) | [chrissotraidis/utp](https://github.com/chrissotraidis/utp) | compatibility-runtime |  |
| [Warcraft II: Tides of Darkness](PC/peonpad/) | [chrissotraidis/peonpad](https://github.com/chrissotraidis/peonpad) | engine-reimplementation |  |
| [White Album 2](PC/white-album-2-mobile/) | [arewhyand/white-album-2-mobile-port](https://github.com/arewhyand/white-album-2-mobile-port) | engine-reimplementation |  |
| [Wolfenstein 3D](PC/wolf3d-ios/) | [sithewok13-dev/ECWolf](https://github.com/sithewok13-dev/ECWolf) | native-ios-port |  |
| [Wonderful Everyday: Down the Rabbit-Hole](PC/subahibi-mobile/) | [arewhyand/subahibi-mobile-port](https://github.com/arewhyand/subahibi-mobile-port) | engine-reimplementation |  |
| [World of Warcraft](PC/inilla/) | [Martze96/iNilla](https://github.com/Martze96/iNilla) | engine-reimplementation |  |

## PS1 (5)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Bust a Groove](PS1/opengroove/) | [Keyaku/OpenGroove](https://github.com/Keyaku/OpenGroove) | decompilation |  |
| [Crash Team Racing](PS1/ctrpad/) | [chrissotraidis/ctrpad](https://github.com/chrissotraidis/ctrpad) | decompilation |  |
| [Silent Hill](PS1/silent-hill-pc/) | [SlickAmogus/sh1pc](https://github.com/SlickAmogus/sh1pc) +1 | decompilation |  |
| [Slam 'n Jam '96 Featuring Magic & Kareem](PS1/slam-n-jam-96-ios/) | [DevZer0D4Y/NativePorts](https://github.com/DevZer0D4Y/NativePorts) | compatibility-runtime |  |
| [Tomb Raider](PS1/openlara/) | [XProger/OpenLara](https://github.com/XProger/OpenLara) | engine-reimplementation |  |

## PS2 (26)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Berserk: Millennium Falcon Hen Seima Senki no Sho](PS2/berserk-ios/) | [DevZer0D4Y/Berserk-iOS](https://github.com/DevZer0D4Y/Berserk-iOS) | static-recompilation |  |
| [Black (PS2 Edition)](PS2/black-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [Downhill Domination](PS2/downhill-domination-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) +2 | static-recompilation |  |
| [Dragon Ball Z: Budokai Tenkaichi 3](PS2/dragon-ball-z-budokai-tenkaichi-3-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [Final Fantasy X](PS2/final-fantasy-x-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [God of War](PS2/god-of-war-ios/) | [ansinerd/GodOfWar-iOS](https://github.com/ansinerd/GodOfWar-iOS) | static-recompilation |  |
| [Gran Turismo 3: A-Spec](PS2/gt3-revisited/) | [matt-pulsipher/GT3-revisited](https://github.com/matt-pulsipher/GT3-revisited) | decompilation |  |
| [Gran Turismo 4](PS2/gt4-revisited/) | [matt-pulsipher/GT4-revisited](https://github.com/matt-pulsipher/GT4-revisited) | decompilation |  |
| [Guitar Hero Encore: Rocks the '80s](PS2/guitar-hero-encore-rocks-the-80s-ps2-ios/) | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | ⚠ |
| [Guitar Hero II](PS2/guitar-hero-ii-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [Hot Shots Tennis](PS2/opentennis/) | [FIZL0/opentennis](https://github.com/FIZL0/opentennis) | engine-reimplementation |  |
| [ICO](PS2/ico-pc/) | [nathanialf/ico-pc](https://github.com/nathanialf/ico-pc) | decompilation |  |
| [Jak and Daxter: The Precursor Legacy](PS2/ottsel/) | [chrissotraidis/ottsel](https://github.com/chrissotraidis/ottsel) | decompilation |  |
| [Jak II](PS2/jak-ii-ios/) | [zschwendi/dark-eco](https://github.com/zschwendi/dark-eco) | decompilation |  |
| [Kingdom Hearts](PS2/kingdom-hearts-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [Legacy of Kain: Blood Omen 2](PS2/blood-omen-2/) | [yikalchev/blood-omen-2-ios-port](https://github.com/yikalchev/blood-omen-2-ios-port) | experimental-proof-of-concept |  |
| [Mortal Kombat: Shaolin Monks](PS2/mortal-kombat-shaolin-monks-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [MX Unleashed](PS2/mx-unleashed-ios/) | [FIZL0/openmx](https://github.com/FIZL0/openmx) | engine-reimplementation |  |
| [Naruto Shippuden: Ultimate Ninja 4](PS2/naruto-ultimate-ninja-4-ps2-ios/) | [royilkom-alt/PS2Apple](https://github.com/royilkom-alt/PS2Apple) | static-recompilation |  |
| [Naruto Shippuden: Ultimate Ninja 5](PS2/naruto-ultimate-ninja-5-ps2-ios/) | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | ⚠ |
| [Need for Speed: Most Wanted (PS2 Edition)](PS2/need-for-speed-most-wanted-ps2-ios/) | [royilkom-alt/applejr-cypwn-mirror](https://github.com/royilkom-alt/applejr-cypwn-mirror) | experimental-proof-of-concept | ⚠ |
| [Ratchet & Clank](PS2/openrac-ios/) | [SubhanHabib/OpenRAC-iOS](https://github.com/SubhanHabib/OpenRAC-iOS) | decompilation |  |
| [Sakura Wars: So Long, My Love](PS2/sakura-wars-rebloom/) | [dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom](https://github.com/dea7hsmiless/Sakura-Wars-So-Long-My-Love-Rebloom) | static-recompilation |  |
| [Sly 2: Band of Thieves](PS2/sly-2-ios/) | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation |  |
| [Sly 3: Honor Among Thieves](PS2/sly-3-ios/) | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation |  |
| [Sly Cooper and the Thievius Raccoonus](PS2/sly-cooper-ios/) | [FridiNaTor1/SafeHouse](https://github.com/FridiNaTor1/SafeHouse) | decompilation |  |

## PS3 (3)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Digger HD](PS3/digger-hd-ios/) | [Awis13/digger-hd-recomp](https://github.com/Awis13/digger-hd-recomp) | static-recompilation |  |
| [inFAMOUS](PS3/infamous-ios/) | [username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon](https://github.com/username-promised-to-me-3000-years-ago/inFAMOUSreborn-AppleSilicon) | static-recompilation |  |
| [inFAMOUS 2](PS3/infamous2-ios/) | [DevZer0D4Y/inFAMOUS2-iOS](https://github.com/DevZer0D4Y/inFAMOUS2-iOS) | static-recompilation |  |

## PS4 (3)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Bloodborne](PS4/bloodborne-ios/) | [nekodesusan-prog/bloodborne-ios](https://github.com/nekodesusan-prog/bloodborne-ios) | experimental-proof-of-concept |  |
| [God of War III Remastered](PS4/god-of-war-3-ios/) | [MohinShaikh5689/god-of-war-3-ios](https://github.com/MohinShaikh5689/god-of-war-3-ios) | compatibility-runtime |  |
| [P.T.](PS4/pt-ios/) | [ignusloki/pt-pc](https://github.com/ignusloki/pt-pc) | engine-reimplementation |  |

## PSVita (4)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Chaos Rings](PSVita/chaos-rings-ios/) | [DuIslingr/CR1-U](https://github.com/DuIslingr/CR1-U) | engine-reimplementation |  |
| [Chaos Rings II](PSVita/chaos-rings-2-ios/) | [DuIslingr/CR2-U](https://github.com/DuIslingr/CR2-U) | engine-reimplementation |  |
| [Chaos Rings III](PSVita/chaos-rings-3-ios/) | [DuIslingr/CR3-U](https://github.com/DuIslingr/CR3-U) | engine-reimplementation |  |
| [Chaos Rings Omega](PSVita/chaos-rings-omega-ios/) | [DuIslingr/CRO-U](https://github.com/DuIslingr/CRO-U) | engine-reimplementation |  |

## SNES (4)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Donkey Kong Country](SNES/dkc1recomp/) | [elliotttate/DKC1Recomp](https://github.com/elliotttate/DKC1Recomp) | static-recompilation |  |
| [EarthBound](SNES/earthbound-duo/) | [shelbyklein/earthbound-duo](https://github.com/shelbyklein/earthbound-duo) | compatibility-runtime |  |
| [SimCity](SNES/urban-recomp/) | [kandowontu2/UrbanRecomp](https://github.com/kandowontu2/UrbanRecomp) | static-recompilation |  |
| [Star Fox](SNES/starfox-enhanced/) | [kandowontu2/starfox-enhanced](https://github.com/kandowontu2/starfox-enhanced) | native-ios-port |  |

## Sega (2)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [OutRunners](Sega/outrunners-port/) | [cheviman/outrunners-port](https://github.com/cheviman/outrunners-port) | decompilation |  |
| [Sonic CD](Sega/rsdkv3-sonic-cd-ios/) | [RadiantDelux/RSDKv3-Decompilation-iOS](https://github.com/RadiantDelux/RSDKv3-Decompilation-iOS) | decompilation |  |

## Sega32X (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Knuckles' Chaotix](Sega32X/chaotix-recompiled/) | [YuutaTsubasa/ChaotixRecompiled](https://github.com/YuutaTsubasa/ChaotixRecompiled) | static-recompilation |  |

## Switch (16)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Animal Crossing: New Horizons](Switch/animal-crossing-new-horizons/) | [huajiaoshu520/acnh-mobile](https://github.com/huajiaoshu520/acnh-mobile) | compatibility-runtime |  |
| [Another Crab's Treasure](Switch/another-crabs-treasure/) | [LNPANDY/NX2Apple](https://github.com/LNPANDY/NX2Apple) | compatibility-runtime | ⚠ |
| [Diablo II: Resurrected](Switch/d2r-mobile/) | [d2r-mobile/d2r-mobile](https://github.com/d2r-mobile/d2r-mobile) | static-recompilation |  |
| [Dragon's Dogma: Dark Arisen](Switch/dragons-dogma-dark-arisen/) | [yikalchev/dragon-dogma-ios-port](https://github.com/yikalchev/dragon-dogma-ios-port) | experimental-proof-of-concept |  |
| [Hollow Knight: Silksong](Switch/silksong-ios/) | none linked | compatibility-runtime |  |
| [JoJo's Bizarre Adventure: All-Star Battle R](Switch/jojo-asbr-ios/) | [DevZer0D4Y/JoJoASBR-iOS](https://github.com/DevZer0D4Y/JoJoASBR-iOS) | compatibility-runtime |  |
| [Kill la Kill -IF-](Switch/kill-la-kill-if-ios/) | [DevZer0D4Y/klk-ios](https://github.com/DevZer0D4Y/klk-ios) | compatibility-runtime |  |
| [Mario Kart 8 Deluxe](Switch/mario-kart-8-deluxe-ios/) | [c0co10/mush8](https://github.com/c0co10/mush8) | compatibility-runtime |  |
| [Minecraft: Story Mode](Switch/minecraft-story-mode-ios/) | [DevZer0D4Y/MinecraftStoryMode-iOS](https://github.com/DevZer0D4Y/MinecraftStoryMode-iOS) | static-recompilation |  |
| [Monster Hunter Generations Ultimate](Switch/mhgu-recomp-ios/) | [cerroverb/MHGURecomp-iOS](https://github.com/cerroverb/MHGURecomp-iOS) +2 | static-recompilation |  |
| [Persona 4 Golden](Switch/p4g-ios/) | [DevZer0D4Y/P4G-iOS](https://github.com/DevZer0D4Y/P4G-iOS) | static-recompilation |  |
| [Rhythm Heaven Groove](Switch/rhythm-heaven-groove/) | [yunzhe2763991572-byte/rhythm-heaven-ios-shell](https://github.com/yunzhe2763991572-byte/rhythm-heaven-ios-shell) | compatibility-runtime |  |
| [Sonic Mania](Switch/sonic-mania-ios/) | [WamWooWam/RSDKv5-Decompilation](https://github.com/WamWooWam/RSDKv5-Decompilation) | decompilation |  |
| [Super Mario Odyssey](Switch/super-mario-odyssey-ios/) | [NicholasDominici/super-mario-odyssey-ios](https://github.com/NicholasDominici/super-mario-odyssey-ios) +1 | compatibility-runtime |  |
| [Umineko: The Symphony of Catbox and Dreams](Switch/open-catbox/) | [vVKamiVv/Open-Catbox-Project](https://github.com/vVKamiVv/Open-Catbox-Project) | engine-reimplementation |  |
| [VA-11 HALL-A: Cyberpunk Bartender Action](Switch/va-11-hall-a/) | [vecStardo/VA-11_ns2ios](https://github.com/vecStardo/VA-11_ns2ios) | compatibility-runtime |  |

## Wii (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Super Mario Galaxy](Wii/galaxypad/) | [chrissotraidis/galaxypad](https://github.com/chrissotraidis/galaxypad) | decompilation |  |

## WiiU (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Tekken Tag Tournament 2: Wii U Edition](WiiU/tekken-tag-tournament-2/) | [PortLibrary/TTT2-iOS](https://github.com/PortLibrary/TTT2-iOS) | static-recompilation |  |

## Xbox (11)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Black (Xbox Edition)](Xbox/black-xbox-ios/) | [jimbon25/Black-iOS](https://github.com/jimbon25/Black-iOS) | static-recompilation |  |
| [Def Jam: Fight for NY](Xbox/def-jam-ffny-ios/) | [Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port](https://github.com/Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port) | static-recompilation |  |
| [Halo: Combat Evolved](Xbox/halo-ce-ios/) | [SnailBBQ/Halo-CE-IOS](https://github.com/SnailBBQ/Halo-CE-IOS) +2 | native-ios-port |  |
| [Jet Set Radio Future](Xbox/jsrf-unleashed/) | [JuMatt/JetSetRadioFuture-Unleashed](https://github.com/JuMatt/JetSetRadioFuture-Unleashed) | static-recompilation |  |
| [Midnight Club 3: DUB Edition Remix](Xbox/midnight-club-3-redub/) | [dea7hsmiless/Midnight-Club-3-ReDUB](https://github.com/dea7hsmiless/Midnight-Club-3-ReDUB) +1 | static-recompilation |  |
| [Need for Speed: Underground 2](Xbox/nfsu2-ios/) | [DevZer0D4Y/nfsu2-ios](https://github.com/DevZer0D4Y/nfsu2-ios) | static-recompilation | ⚠ |
| [Psi-Ops: The Mindgate Conspiracy](Xbox/psi-ops-ios/) | [Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port](https://github.com/Wahadinho/Psi-Ops-The-Mindgate-Conspiracy-iOS-MacOS-Native-Port) | static-recompilation |  |
| [Shadow the Hedgehog](Xbox/shadow-the-hedgehog-ios/) | [hiperema95-ctrl/edgyios](https://github.com/hiperema95-ctrl/edgyios) | static-recompilation |  |
| [Tom Clancy's Ghost Recon 2](Xbox/ghost-recon-2-ios/) | [Wahadinho/Ghost-Recon-2-OG-Xbox-native-port-to-MacOS-iOS](https://github.com/Wahadinho/Ghost-Recon-2-OG-Xbox-native-port-to-MacOS-iOS) | static-recompilation |  |
| [Tom Clancy's Ghost Recon 2: Summit Strike](Xbox/ghost-recon-2-summit-strike-ios/) | [Wahadinho/Ghost-Recon-2-Summit-Strike-Native-OG-Xbox-Port-for-MacOS-iOS](https://github.com/Wahadinho/Ghost-Recon-2-Summit-Strike-Native-OG-Xbox-Port-for-MacOS-iOS) | static-recompilation |  |
| [Tom Clancy's Splinter Cell: Double Agent](Xbox/splinter-cell-double-agent-ios/) | [wahadinho/scda-xberecomp-iosport](https://github.com/wahadinho/scda-xberecomp-iosport) | static-recompilation |  |

## Xbox360 (34)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Battlefield 3](Xbox360/bf3-pocket/) | [LoveRecompWithAI/bf3-pocket](https://github.com/LoveRecompWithAI/bf3-pocket) | static-recompilation |  |
| [Call of Duty: Black Ops III](Xbox360/bo3-recomp/) | [arieco57/bo3-recomp](https://github.com/arieco57/bo3-recomp) | static-recompilation |  |
| [Castlevania: Harmony of Despair](Xbox360/castlevania-harmony-of-despair/) | [Dojutsu/Harmony-of-Despair](https://github.com/Dojutsu/Harmony-of-Despair) | static-recompilation |  |
| [Dante's Inferno](Xbox360/dante-inferno/) | [PortLibrary/hells-gate-ios](https://github.com/PortLibrary/hells-gate-ios) | static-recompilation |  |
| [Devil May Cry 4](Xbox360/dmc4-ios/) | [trishatiqui1224-ai/dmc4-ios](https://github.com/trishatiqui1224-ai/dmc4-ios) | static-recompilation | ⚠ |
| [Fight Night Champion](Xbox360/fight-night-champion-ios/) | [trishatiqui1224-ai/fnc-ios](https://github.com/trishatiqui1224-ai/fnc-ios) | static-recompilation |  |
| [Forza Horizon](Xbox360/forza-horizon-ios/) | [Wahadinho/Forza-Horizon-x360-Native-iOS-Port](https://github.com/Wahadinho/Forza-Horizon-x360-Native-iOS-Port) | static-recompilation |  |
| [Forza Horizon 2](Xbox360/forza-horizon-2/) | [PortLibrary/forza-horizon-2-ios](https://github.com/PortLibrary/forza-horizon-2-ios) | static-recompilation |  |
| [GoldenEye 007 (Xbox 360 Edition)](Xbox360/goldeneye-xbla-recomp-ios/) | [rebelancap/GoldenEye-Recomp-ios](https://github.com/rebelancap/GoldenEye-Recomp-ios) | static-recompilation |  |
| [Grand Theft Auto IV](Xbox360/theft4/) | [KoreanSeats1/Theft4](https://github.com/KoreanSeats1/Theft4) +1 | static-recompilation |  |
| [Grand Theft Auto V](Xbox360/gtav-recomp/) | [andrewnakas/gtav-recomp](https://github.com/andrewnakas/gtav-recomp) | static-recompilation |  |
| [Halo 3](Xbox360/halo-3-ios/) | [IGVartolu/halo3-ios-port-beta](https://github.com/IGVartolu/halo3-ios-port-beta) +1 | experimental-proof-of-concept | ⚠ |
| [Left 4 Dead 2](Xbox360/l4d2-recomp-ios/) | [trishatiqui1224-ai/L4D2_IOS](https://github.com/trishatiqui1224-ai/L4D2_IOS) | static-recompilation |  |
| [Midnight Club: Los Angeles](Xbox360/mcla-4ios/) | [KoreanSeats1/MCLA-4iOS](https://github.com/KoreanSeats1/MCLA-4iOS) | static-recompilation |  |
| [Minecraft: Xbox 360 Edition](Xbox360/mcx360-edition-ios/) | [DevZer0D4Y/MCX360-EDITION](https://github.com/DevZer0D4Y/MCX360-EDITION) | static-recompilation |  |
| [Need for Speed: Carbon](Xbox360/speedbreaker-carbon/) | [SpeedBreakerProject/speedbreaker-carbon](https://github.com/SpeedBreakerProject/speedbreaker-carbon) | static-recompilation |  |
| [Need for Speed: Most Wanted (Xbox 360 Edition)](Xbox360/speedbreaker/) | [SpeedBreakerProject/speedbreaker](https://github.com/SpeedBreakerProject/speedbreaker) +1 | static-recompilation |  |
| [NieR Gestalt](Xbox360/nier-gestalt/) | [Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS](https://github.com/Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS) | static-recompilation |  |
| [Peggle 2](Xbox360/peggle-2-recomp/) | [Goaisim/Peggle-2-Recomp](https://github.com/Goaisim/Peggle-2-Recomp) | static-recompilation |  |
| [Prototype](Xbox360/prototype-ios/) | none linked | static-recompilation |  |
| [Rayman Legends](Xbox360/rayman-legends/) | [E5N97/Rayman-legends-iOS](https://github.com/E5N97/Rayman-legends-iOS) | static-recompilation |  |
| [SEGA Superstars Tennis](Xbox360/sega-superstars-tennis-ios/) | [DevZer0D4Y/SegaSuperstarsTennis-iOS](https://github.com/DevZer0D4Y/SegaSuperstarsTennis-iOS) | static-recompilation |  |
| [Skate 2](Xbox360/skate-2-ios/) | [DevZer0D4Y/Skate2-iOS](https://github.com/DevZer0D4Y/Skate2-iOS) | static-recompilation |  |
| [Skate 3](Xbox360/skate3-recomp-ios/) | [andrewnakas/skate3-ios-setup](https://github.com/andrewnakas/skate3-ios-setup) | static-recompilation |  |
| [Sonic Free Riders](Xbox360/sonic-free-riders-ios/) | [DevZer0D4Y/SonicFreeRiders-iOS](https://github.com/DevZer0D4Y/SonicFreeRiders-iOS) +1 | static-recompilation |  |
| [Sonic Generations](Xbox360/sonic-generations-ios/) | [DevZer0D4Y/SonicGenerations-iOS](https://github.com/DevZer0D4Y/SonicGenerations-iOS) | static-recompilation |  |
| [Sonic the Hedgehog 2006](Xbox360/marathon-recompiled-ios/) | [DevZer0D4Y/MarathonRecompilediOS](https://github.com/DevZer0D4Y/MarathonRecompilediOS) | static-recompilation |  |
| [Sonic Unleashed](Xbox360/unleashed-recompiled-ios/) | [DevZer0D4Y/UnleashedRecompilediOS](https://github.com/DevZer0D4Y/UnleashedRecompilediOS) +1 | static-recompilation |  |
| [Spider-Man: Edge of Time](Xbox360/spider-man-edge-of-time/) | [PortLibrary/edge-of-time-ios](https://github.com/PortLibrary/edge-of-time-ios) | static-recompilation |  |
| [Tekken 6](Xbox360/tekken-6-ios/) | [trishatiqui1224-ai/tekken6-ios](https://github.com/trishatiqui1224-ai/tekken6-ios) | static-recompilation | ⚠ |
| [The Simpsons Game](Xbox360/the-simpsons-game-ios/) | [DevZer0D4Y/TheSimpsonsGame-iOS](https://github.com/DevZer0D4Y/TheSimpsonsGame-iOS) | static-recompilation |  |
| [Unreal Tournament 3](Xbox360/ut3-ios/) | [DevZer0D4Y/UT3-iOS](https://github.com/DevZer0D4Y/UT3-iOS) | static-recompilation |  |
| [Viva Pinata: Trouble in Paradise](Xbox360/retip/) | [SolarCookies/TiP-Recomp](https://github.com/SolarCookies/TiP-Recomp) | static-recompilation |  |
| [WWE SmackDown vs. Raw 2011](Xbox360/wwe-svr11-ios/) | [Ke619/WWE-SvR11-IOS](https://github.com/Ke619/WWE-SvR11-IOS) | static-recompilation |  |

## XboxOne (1)

| Game | Main upstream | Classification | |
|---|---|---|---|
| [Minecraft: Xbox One Edition](XboxOne/minecraft-xbox-one-edition-ios/) | [DevZer0D4Y/MCXONE-iOS](https://github.com/DevZer0D4Y/MCXONE-iOS) | static-recompilation |  |

⚠ = a linked repository tracks material that must not be imported (IPAs, console executables).
