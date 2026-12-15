#!/bin/sh
# lift_and_build_ios.sh -- the iOS build from a decrypted executable, end to end.
#
#   IF2_EXE=BCES01143-01.00 ios/tools/lift_and_build_ios.sh <work>
#
# <work> holds:  infamous2/game/EBOOT.elf      decrypted with `rpcs3 --decrypt EBOOT.BIN`
#                infamous2/fw/{liblv2,libsysmodule,libsre}.prx   (`rpcs3 --decrypt` of
#                firmware 4.93's dev_flash/sys/external/*.sprx; install the firmware with
#                `rpcs3 --headless --installfw PS3UPDAT.PUP` -- the GUI mode waits on a dialog)
# and gets:      infamous2-lle/ (port sources + lifted code), build-ios/ (the .app)
#
# Environment: PREFIX = the iOS dependency prefix (glslang 16.6.0, SPIRV-Cross C API,
# SDL3; ios/README.md), PY = the toolkit venv's python, JOBS (default 4).
#
# What differs per executable (IF2_EXE) -- everything else is found in the EBOOT:
#                         NPUA80638-01.03 (= BCUS98125 1.04)   BCES01143-01.00 (EU disc)
#   ppu_lifter --code-end 0x742e18                             0x6eb2b0
#   Wws_Job policy module EA 0x8E5B00 (file 0x8D5B00)          EA 0x887100 (file 0x877100)
#   spu_0000 extra entries spu_0000_at_007FA100                spu_0000_at_0079B980 (same LS)
#   job-module extras     ab654d30fd90_efe70, cbb4b5c85d75_e59f8   (modules differ: none yet)
# The policy module is the same 11904 bytes (SHA-1 50dc1c2c...) in both.
set -e
work=$(cd "$1" && pwd)
repo=$(cd "$(dirname "$0")/../.." && pwd)
IF2_EXE="${IF2_EXE:-NPUA80638-01.03}"
PREFIX="${PREFIX:?set PREFIX to the iOS dependency prefix (ios/README.md)}"
PY="${PY:-$repo/.venv/bin/python}"
JOBS="${JOBS:-4}"
T="$repo/ps3recomp-fork/tools"
export PS3RECOMP="$repo/ps3recomp-fork"

case "$IF2_EXE" in
NPUA80638-01.03) CODE_END=0x742e18; PM_EA=008E5B00; PM_OFF=0x8D5B00; SPU0=spu_0000_at_007FA100
                 JOB_EXTRA="jobmod_ab654d30fd90_efe70:0x15280,0x155EC jobmod_cbb4b5c85d75_e59f8:0x6C44,0x6C64" ;;
BCES01143-01.00) CODE_END=0x6eb2b0; PM_EA=00887100; PM_OFF=0x877100; SPU0=spu_0000_at_0079B980
                 JOB_EXTRA="" ;;
*) echo "IF2_EXE=$IF2_EXE: expected NPUA80638-01.03 or BCES01143-01.00" >&2; exit 1 ;;
esac

port="$work/infamous2-lle"
mkdir -p "$port/tools" "$port/out"
src="$repo/infamous2-lle"
for f in CMakeLists.txt main.cpp stubs.cpp gpu_light.c gpu_ssao.c ssao_gpu.c ssao_gpu.h edge_watch.c \
         game_clock.c game_patches.cpp run.sh config.toml heartbeat.c mesh_trim.c macos_host.m \
         Info.plist.in window_icon.png; do
    cp "$src/$f" "$port/"
done
cp "$src"/tools/*.py "$src"/tools/*.sh "$src/tools/log_triage_known.txt" "$port/tools/"
cd "$port"
E=../infamous2/game/EBOOT.elf

echo "== firmware"
rm -rf lle lle_spu
for m in liblv2:0x30000000 libsysmodule:0x30180000 libsre:0x30100000; do
    "$PY" "$T/lift_firmware_module.py" "../infamous2/fw/${m%%:*}.prx" --base "${m##*:}" --out "lle/${m%%:*}"
done
"$PY" "$T/lift_firmware_spu.py" --module-dir lle/libsre --base 0x30100000 --name libsre --first-image-id 100 \
    --body 0x21480:0x2200:0xA00:0xA00:0x2110 --body 0x23680:0x1E40:0xA00:0xA00:0x1C80 \
    --body 0x2A180:0x3DA0:0xA00:0xA00:0x3D00 --out lle_spu

echo "== PPU"
rm -rf recompiled
"$PY" "$T/ppu_loader.py" "$E" -o out/
"$PY" "$T/ppu_lifter.py" "$E" --functions out/EBOOT.functions.json --hle-stubs out/EBOOT.imports.json \
    --code-end "$CODE_END" --max-chunk-lines 150000 --jobs "$JOBS" --output recompiled/

echo "== SPU"
rm -rf spu
"$PY" "$T/extract_spu_images.py" "$E" -o spu/images
dd if="$E" of=out/wwsjob_pm.bin bs=1 skip=$((PM_OFF)) count=11904 2>/dev/null
[ "$(shasum out/wwsjob_pm.bin | cut -c1-8)" = 50dc1c2c ] || { echo "no Wws_Job policy module at $PM_OFF" >&2; exit 1; }
"$PY" "$T/wrap_spu_elf.py" out/wwsjob_pm.bin --base 0xA00 --entry 0xA00 --out "spu/images/wwsjob_pm_at_$PM_EA.elf"
"$PY" "$T/build_spu_workloads.py" --images spu/images --lifted spu --out spu/spu_workloads.c \
    --register-fn infamous2_spu_register_all --constructor --title infamous2 --eboot "$E" \
    --extra-funcs "wwsjob_pm_at_$PM_EA=0xA2C" --extra-funcs "$SPU0=0x9C84,0x9DB8"

echo "== job modules"
"$PY" tools/extract_eboot_jobmods.py "$E" --out spu/jobmods
"$PY" "$T/lift_jobmods.py" --jobmods spu/jobmods --out spu --register spu/jobmods_register.c --symbol-prefix infamous2
for je in $JOB_EXTRA; do
    "$PY" tools/relift_jobmod.py "${je%%:*}" --extra "${je##*:}" --jobmods spu/jobmods --out spu
done
"$PY" tools/relift_jobmod.py jobmod_d0d15ec83992_ea2a0 --insn-guard 0xA7C0=infamous2_edge_skip_trim \
    --jobmods spu/jobmods --out spu
"$PY" tools/lift_datamods.py "$E" --out spu --extra 0x6C44,0x6C64
"$PY" tools/lift_relocmods.py "$E" --out spu

echo "== iOS build"
PKG_CONFIG_LIBDIR="$PREFIX/lib/pkgconfig" cmake -S "$port" -B "$work/build-ios" -G Ninja \
    -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_FIND_ROOT_PATH="$PREFIX" \
    -DPS3RECOMP_DIR="$repo/ps3recomp-fork" -DPS3RECOMP_IOS_SDL2_SHIM="$repo/ios/sdl2shim" \
    -DPS3IOS_DIR="$repo/ios" -DIF2_EXE="$IF2_EXE" -DPython3_EXECUTABLE="$PY"
ninja -C "$work/build-ios" -j "$JOBS"
echo "built: $work/build-ios/Infamous2Recomp.app"
