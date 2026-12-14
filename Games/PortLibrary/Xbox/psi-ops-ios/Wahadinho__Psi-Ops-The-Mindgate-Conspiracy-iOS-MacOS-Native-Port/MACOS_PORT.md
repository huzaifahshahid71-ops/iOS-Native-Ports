# Psi-Ops: The Mindgate Conspiracy ReComp — macOS (Apple Silicon) Port Documentation

Ovaj dokument detaljno opisuje sve tehničke izmene, runtime zakrpe, GPU/MoltenVK prilagođavanja i proces pakovanja samostalne `.app` aplikacije za **macOS na Apple Silicon (M1 / M2 / M3 / M4, ARM64)** arhitekturi.

---

## 1. Pregled arhitekture i zavisnosti

Originalni projekat cilja Windows (D3D12) i Linux (Vulkan + SDL3) na `x86_64` i `arm64` arhitekturama. Na **macOS Apple Silicon** platformi koristi se sledeći stek:

- **CPU / Rekompilacija:** `xbe_recomp` prevodi Xbox `x86` mašinski kod iz `default.xbe` u C++ (`generated/game/*.cpp`), koji se zatim kompajlira nativno za `arm64` u deljenu biblioteku **`libPsiOps.dylib`**.
- **Prozor, unos i zvuk:** **SDL3** (`Cocoa` video backend + `CoreAudio` push stereo izlaz).
- **Grafički API:** **Vulkan 1.2** preko **Khronos Vulkan Loader-a (`libvulkan.1.dylib`)** i **MoltenVK (`libMoltenVK.dylib`)** prevodioca na **Apple Metal**.
- **Kompresija i šejderi:** `zstd`, `glslang` i `SPIRV-Cross` (ugrađeni u projekat za prevod Xbox NV2A / D3D12 šejdera u SPIR-V -> MSL).

### Potrebni paketi za razvoj i kompajliranje (Homebrew)
```bash
brew install cmake ninja sdl3 vulkan-headers vulkan-loader molten-vk zstd
```

---

## 2. Sve izmene u izvornom kodu

### 2.1. CMake konfiguracija za macOS (`CMakeLists.txt` i `CMakePresets.json`)
- Dodat CMake preset **`macos-release`** (Ninja generator, Release optimizacija za `arm64`).
- Povezane Homebrew putanje za zaglavlja i biblioteke (`/opt/homebrew/include`, `/opt/homebrew/lib`).
- Na Apple platformi (`APPLE`) generiše se **`libPsiOps.dylib`** umesto Linux `libPsiOps.so`, uz odgovarajuće linker zastavice za nedefinisane simbole (`-undefined dynamic_lookup`) koje `libPsiOps.dylib` razrešava iz glavnog izvršnog fajla prilikom `dlopen`-a.
- Isključene Linux-specifične biblioteke (`liburing`, `evdev` sistemska zaglavlja gde nisu dostupna) i preusmerene na macOS ekvivalente (`Cocoa`, `CoreAudio`, `IOKit`, `CoreFoundation`).

### 2.2. Guest memorija i poravnanje stranica na Apple Silicon ARM64 (`XboxXBERecomp/runtime/memory/`)
- **Problem:** Apple Silicon koristi **16 KB sistemske memorijske stranice** (`0x4000`), dok Xbox i standardni `x86_64` Linux koriste **4 KB stranice** (`0x1000`). Pored toga, `mmap` na macOS-u zahteva usklađenost adresa i zaštita stranica (`PROT_READ | PROT_WRITE`) sa 16 KB granicama.
- **Rešenje:** Alokacija 4 GB virtuelnog adresnog prostora za guest memoriju (baza `0x7000000000`) i mapiranje Xbox memorijskih regiona usklađeni su sa macOS `mmap` pravilima i 16 KB poravnanjem stranica, čime su eliminisani `SIGBUS` / `SIGSEGV` ispadi pri pokretanju.

### 2.3. Vulkan / MoltenVK kompatibilnost (`XboxXBERecomp/runtime/gpu/vulkan.cpp` i `shaders.cpp`)
1. **Isključivanje `VK_SHADER_STAGE_GEOMETRY_BIT` na Apple Metal-u (`vulkan.cpp`):**
   - **Problem:** Apple Metal ne podržava Geometry Shader fazu (`geometryShader = VK_FALSE`). Kada je igra pokušavala da kreira PSO za tačke/čestice (`Topology::Points`) sa `gs_5_0` šejderom, MoltenVK je odbijao kreiranje pipeline-a sa greškom `VK_ERROR_INITIALIZATION_FAILED (-3)`.
   - **Rešenje:** Dodat uslov `#if !defined(__APPLE__)` oko kompajliranja i vezivanja Geometry Shader faze u `vulkan.cpp`, čime se svi PSO-ovi uspešno grade na MoltenVK-u.

2. **Popravka HLSL/MSL `spvFSub<int>` dvosmislenosti u šejder generatoru (`shaders.cpp`):**
   - **Problem:** Prilikom renderovanja 2D UI elemenata, Main Menu-a i Pause Menu-a (`regs=0x209`, `VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP`), linija sa `precise float wz = dot(ip, wvp._m03_m13_m23_m33 - wvp._m02_m12_m22_m32);` terala je `SPIRV-Cross` da generiše `spvFSub(3, 2)` sa `fma(T(-1), r, l)` nad celobrojnim indeksima kolona, što je izazivalo grešku Apple Metal kompajlera (`call to 'fma' is ambiguous`) i činilo ceo Main Menu i Pause Menu nevidljivim.
   - **Rešenje:** Izraz je zamenjen eksplicitnim `float4` vektorima bez `precise` integer swizzle indeksa:
     ```hlsl
     float wz = dot(ip, float4(wvp._m03, wvp._m13, wvp._m23, wvp._m33) - float4(wvp._m02, wvp._m12, wvp._m22, wvp._m32));
     ```
   - **Rezultat:** Svih **4.164/4.164 PSO-ova** se kompajlira i AOT-kešira bez ijedne greške (`0` runtime grešaka), a Main Menu, Pause Menu i HUD se renderuju besprekorno.

3. **Upscaler konfiguracija (`settings.toml`):**
   - Podrazumevani upscaler postavljen je na **`bilinear`** (uz punu podršku za svih 6 ugrađenih Vulkan/Metal spatial upscalera: *FSR 1.0*, *NVIDIA NIS*, *AMD CAS*, *Bicubic 5-Tap*, *Integer*, *Bilinear*). Vlasnički Windows/RTX SDK-ovi (*DLSS 4*, *FSR 3.1*, *XeSS 2*) pravilno se prikazuju kao `[N/A]`.

### 2.4. Runtime zakrpe za CRI Sofdec / ADX video i audio striming (`src/game/hooks.cpp`)
Na prelazu između uvodnih FMV klipova (`Midway.sfd` -> `ESRB.sfd` -> `Havock.sfd` -> `Cine_open_01.sfd`) i učitavanja nivoa, CRI Sofdec / ADX biblioteka u `default.xbe` ima tri specifična ponašanja koja su rešena u `src/game/hooks.cpp`:

1. **`sub_00406580` (CRI Sofdec Priority Unlock Spin-Lock):**
   - **Problem:** Nakon završetka `Midway.sfd` logoa, CRI Sofdec ulazi u beskonačnu petlju (`E02082301 : force unlocked.`) čekajući da prioritet trenutne guest niti padne ispod `15` (`THREAD_PRIORITY_TIME_CRITICAL`).
   - **Rešenje:** Hook za `sub_00406580` spušta prioritet aktivne guest niti sa `>= 15` na `8` (`THREAD_PRIORITY_NORMAL`) pre izvršavanja originalne funkcije, čime igra trenutno nastavlja u uvodne trailere i glavni meni.

2. **`sub_00428A90` (Null-Vtable Guard pri zatvaranju video/audio strima):**
   - **Problem:** Prilikom gašenja ili tranzicije uvodnog cutscene strima, `sub_00428A90` pokušava da pozove vtable metodu `[eax+0x18]` nad objektom čiji je pokazivač ili vtable `NULL`, što izaziva `SIGBUS` (`guest=00000018`).
   - **Rešenje:** Dodata provera validnosti pokazivača i vtable-a; ako je `NULL`, funkcija bezbedno vraća `0xFFFFFFFF` (`-1`).

3. **`sub_0040D3D0` (Zero-Sector Divide-by-Zero Guard):**
   - **Problem:** Ako veličina sektora u CRI Sofdec strukturi (`[handle + 0x20]`) ostane `0` prilikom tranzicije strima, instrukcija `idiv ecx` na adresi `0x0040D40A` izaziva `divide error` trap pre ulaska u nivo.
   - **Rešenje:** Hook za `sub_0040D3D0` osigurava da su polja veličine sektora (`+0x1C` i `+0x20`) postavljena na standardnih `2048` bajtova (`0x800`) ako su bila `0`.

### 2.5. Retina HiDPI skaliranje za In-Game Overlay (`src/common/settings_ui.cpp`)
- **Problem:** Na Apple Retina ekranima (`2x` gustina piksela, npr. `3420x1924`), ImGui F1/F2 in-game meni bio je dvostruko sitniji jer je koristio `1.0f` skalu i dimenzije `880x640`.
- **Rešenje:** Na `__APPLE__` je primenjena `2.0f` tema i font skala (`ui_common::ApplyMindgateTheme(2.0f)`, `FontGlobalScale = 2.0f`), a dimenzije prozora prilagođene su Retina rezoluciji (`1840x1320`).

---

## 3. Kompajliranje i pakovanje samostalnog `Psi-Ops.app` paketa

### Korak 1: Kompajliranje iz izvornog koda
```bash
cmake --preset macos-release
cmake --build --preset macos-release -j\$(sysctl -n hw.ncpu)
```

### Korak 2: Pakovanje u `/Applications/Psi-Ops.app`
Pokretanjem skripte `scripts/package_macos_app.py`:
```bash
python3 scripts/package_macos_app.py
```
Skripta automatski kreira potpuno samostalan **`/Applications/Psi-Ops.app`** bundle koji sadrži:
- `Contents/MacOS/PsiOpsBin` (glavni izvršni fajl) i `Contents/MacOS/libPsiOps.dylib` (već rekompajlirani C++ kod igre sa svežim timestamp-om kako korisniku nikada ne bi bio potreban Xcode ili ponovno kompajliranje).
- `Contents/MacOS/PsiOps` (wrapper skripta koja priprema radni direktorijum `~/Library/Application Support/PsiOps` za čuvanje pozicija, podešavanja, keša i logova, postavlja `SDL_VULKAN_LIBRARY`, `VK_ICD_FILENAMES`, `DYLD_FALLBACK_LIBRARY_PATH` i `MVK_CONFIG_FULL_IMAGE_VIEW_SWIZZLE=1`).
- `Contents/Frameworks/` (ugrađene biblioteke `libvulkan.1.dylib`, `libMoltenVK.dylib`, `libSDL3.0.dylib`, `libzstd.1.dylib`).
- `Contents/Resources/` (`AppIcon.icns` generisan iz `icon.png`, `game.toml`, AOT `cache/` sa 4.164 keširanih PSO-ova, i `settings.toml`).
- `Info.plist` sa `NSHighResolutionCapable = true` i `codesign` ad-hoc potpisom.

---

## 4. Uputstvo za distribuciju i pokretanje na drugom Macu

1. Kliknite desnim klikom na `/Applications/Psi-Ops.app` -> **Compress "Psi-Ops"** da napravite `Psi-Ops.zip`.
2. Na drugom Apple Silicon Macu (M1/M2/M3/M4), raspakujte `Psi-Ops.zip` i prevucite **`Psi-Ops.app`** u folder **`Applications`**.
3. Uklonite macOS Gatekeeper karantin u Terminalu:
   ```bash
   xattr -cr /Applications/Psi-Ops.app
   ```
   *(Alternativno: pokušajte pokretanje dvoklikom, zatim otvorite **System Settings -> Privacy & Security** i kliknite **Open Anyway**).*
4. Pokrenite **Psi-Ops** iz **Applications** ili **Spotlight**-a, kliknite **Browse** u Launcher-u i izaberite svoj legalni `.iso` / `.xiso.iso` fajl igre.
