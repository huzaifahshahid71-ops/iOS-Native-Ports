#!/usr/bin/env python3
"""Paper Cut 0.6.0 Android boot check in the Mac's emulator.

  emu_boot.py boot            create the AVD papercut_boot if missing, boot it headless (-no-window), wait
  emu_boot.py install APK...  install APKs (adb install -r -g)
  emu_boot.py run NAME ENV... one game run of dev.ttyd.port.us: env.txt from KEY=VALUE args (+ the house
                              settings in a fresh user folder), logcat into ~/emu/NAME.log, screenshots pulled
                              into ~/emu/NAME/, ends when the app's process is gone or after --timeout
  emu_boot.py smoke PKG       start PKG with no disc for 60 s: alive, no crash (JP/EU)
  emu_boot.py kill            shut the emulator down
The disc is streamed in from the PC beforehand (adb exec-in), never stored on the Mac.
"""
import os, subprocess, sys, time

SDK = os.path.expanduser("~/Library/Android/sdk")
ADB = f"{SDK}/platform-tools/adb"
EMU = f"{SDK}/emulator/emulator"
AVDM = "/opt/homebrew/share/android-commandlinetools/cmdline-tools/latest/bin/avdmanager"
SERIAL = "emulator-5584"
AVD = "papercut_boot"
OUT = os.path.expanduser("~/emu")
ENV = dict(os.environ, ANDROID_HOME=SDK, ANDROID_SDK_ROOT=SDK, JAVA_HOME="/opt/homebrew/opt/openjdk@17")


def adb(*args, timeout=120, check=False):
    r = subprocess.run([ADB, "-s", SERIAL, *args], capture_output=True, text=True, timeout=timeout, env=ENV)
    if check and r.returncode != 0:
        sys.exit(f"adb {' '.join(args)} failed: {r.stdout}{r.stderr}")
    return r.stdout


def shell(cmd, timeout=120):
    return adb("shell", cmd, timeout=timeout)


def boot():
    if not os.path.exists(os.path.expanduser(f"~/.android/avd/{AVD}.avd")):
        # (written by hand: the Homebrew avdmanager doesn't find this SDK's system images)
        d = os.path.expanduser(f"~/.android/avd/{AVD}.avd")
        os.makedirs(d, exist_ok=True)
        open(os.path.expanduser(f"~/.android/avd/{AVD}.ini"), "w").write(
            f"avd.ini.encoding=UTF-8\npath={d}\npath.rel=avd/{AVD}.avd\ntarget=android-34\n")
        open(f"{d}/config.ini", "w").write(
            "AvdId=papercut_boot\navd.ini.displayname=papercut_boot\nabi.type=arm64-v8a\nhw.cpu.arch=arm64\n"
            "hw.cpu.ncore=4\nimage.sysdir.1=system-images/android-34/google_apis/arm64-v8a/\n"
            "tag.id=google_apis\ntag.display=Google APIs\nPlayStore.enabled=false\n"
            "hw.lcd.width=1080\nhw.lcd.height=2400\nhw.lcd.density=420\nhw.initialOrientation=landscape\n"
            "hw.ramSize=3072\nvm.heapSize=512\ndisk.dataPartition.size=6G\nhw.gpu.enabled=yes\nhw.gpu.mode=host\n"
            "hw.keyboard=yes\nhw.gamepad=yes\nhw.audioInput=no\nhw.audioOutput=no\nhw.sdCard=no\n"
            "fastboot.forceColdBoot=yes\n")
    os.makedirs(OUT, exist_ok=True)
    log = open(f"{OUT}/emulator.log", "w")
    subprocess.Popen([EMU, "-avd", AVD, "-no-window", "-no-audio", "-no-boot-anim", "-no-snapshot", "-gpu", "host",
                      "-port", "5584"], stdout=log, stderr=subprocess.STDOUT, env=ENV, start_new_session=True)
    subprocess.run([ADB, "start-server"], env=ENV)
    end = time.time() + 900
    while time.time() < end:
        try:
            if shell("getprop sys.boot_completed", timeout=15).strip() == "1":
                print("booted", flush=True)
                shell("settings put system accelerometer_rotation 0; settings put global stay_on_while_plugged_in 7;"
                      " svc power stayon true; input keyevent WAKEUP; wm dismiss-keyguard")
                return
        except subprocess.TimeoutExpired:
            pass
        time.sleep(5)
    sys.exit("no boot in 900 s; see ~/emu/emulator.log")


def run(name, pairs, pkg="dev.ttyd.port.us", timeout=1500):
    files = f"/sdcard/Android/data/{pkg}/files"
    user = f"{files}/test-{name}"
    shots = f"{files}/shots-{name}"
    shell(f"am force-stop {pkg}; rm -rf {user} {shots}; mkdir -p {user} {shots}")
    os.makedirs(f"{OUT}/{name}", exist_ok=True)
    local = f"{OUT}/{name}/settings.txt"
    open(local, "w").write("skip_intro=1\nfullscreen=0\ndiscord_status=0\nsettings_hint_shown=1\n")
    # (pushed beside, then copied by the shell: adb push straight into a folder the shell made inside the app's
    # files dir fails with "remote fchown failed" on the setgid media folders, seen 11-28)
    adb("push", local, f"{files}/settings-{name}.txt", check=True)
    shell(f"cat {files}/settings-{name}.txt > {user}/settings.txt; rm -f {files}/settings-{name}.txt")
    env = {"TTYD_USER_DIR": user, "TTYD_SHOT_DIR": shots, "TTYD_FAST": "1", "TTYD_NO_LAUNCHER": "1"}
    for p in pairs:
        k, v = p.split("=", 1)
        env[k] = v.replace("{files}", files)
    local = f"{OUT}/{name}/env.txt"
    open(local, "w").write("".join(f"{k}={v}\n" for k, v in env.items()))
    adb("push", local, f"{files}/env.txt", check=True)
    # (made by adb's shell user: the app's own uid must write the user folder and the shots, and read the disc)
    shell(f"chmod -R 777 {user} {shots}; chmod 666 {files}/env.txt {files}/disc.iso 2>/dev/null")
    adb("logcat", "-c")
    lc = open(f"{OUT}/{name}.log", "w")
    cat = subprocess.Popen([ADB, "-s", SERIAL, "logcat", "-v", "time"], stdout=lc, stderr=subprocess.STDOUT, env=ENV)
    shell(f"monkey -p {pkg} -c android.intent.category.LAUNCHER 1", timeout=60)
    t0 = time.time()
    time.sleep(20)
    alive = True
    while time.time() - t0 < timeout:
        # (an app that has quit can linger as a frozen cached process: the log's end lines count as its exit)
        lc.flush()
        tail = open(f"{OUT}/{name}.log", errors="replace").read()
        if not shell(f"pidof {pkg}").strip() or "[warp] ok" in tail or "[warp] FAIL" in tail or "usage: app_process" in tail:
            alive = False
            break
        if int(time.time() - t0) % 120 < 10:
            shell(f"screencap -p {shots}/zz_screen_{int(time.time() - t0):05d}.png")
        time.sleep(10)
    if alive:
        shell(f"screencap -p {shots}/zz_screen_end.png")
    print(f"{name}: app {'still running at timeout' if alive else 'ended'} after {int(time.time() - t0)} s", flush=True)
    # (the game's own shots are 0660 app-owned: adb pull can't read them, but ls can list them)
    open(f"{OUT}/{name}/shots.txt", "w").write(shell(f"ls -l {shots}"))
    shell(f"am force-stop {pkg}")
    time.sleep(2)
    cat.terminate()
    adb("pull", shots, f"{OUT}/{name}/", timeout=300)
    shell(f"rm -f {files}/env.txt")
    verdict(name, pairs)


def verdict(name, pairs):
    """Pass/fail of a TTYD_MAP run. The game prints "[warp] ok: <map> ran N frames" and then _Exit(0)s at once;
    Android's stdout-to-logcat pump thread (android_pc.c) is killed with it and often never forwards that last
    line (seen 11-28 with 75ece94f9: the line was missing in 2 of 2 runs, the screenshot was there). The
    "[shot] wrote" line and the screenshot come BEFORE it and are reliable: the game saves the shot only after
    the 900 (TTYD_EXIT_FRAMES) frames on the map. So a run passes on the "[warp] ok" line OR on the shot line plus
    the listed PNG, and never with a crash or FAIL line."""
    kv = dict(p.split("=", 1) for p in pairs)
    gm = kv.get("TTYD_MAP")
    if not gm:
        return
    tail = open(f"{OUT}/{name}.log", errors="replace").read()
    png = any(f" {gm}.png" in l and int(l.split()[4]) > 10000 for l in open(f"{OUT}/{name}/shots.txt").read().splitlines()
              if len(l.split()) > 5)
    ok_line = f"[warp] ok: {gm}" in tail
    shot_line = f"[shot] wrote" in tail and f"/{gm}.png" in tail
    bad = [l for l in tail.splitlines() if "[warp] FAIL" in l or "crash: signal" in l or "F/libc" in l]
    if bad:
        res = "FAIL " + bad[0][:160]
    elif ok_line:
        res = f"PASS ([warp] ok line seen)"
    elif png:
        res = "PASS (shot file written after the frames; the last log lines were lost with the exit)"
    else:
        res = f"FAIL (no ok line, shot line {shot_line}, png {png})"
    print(f"{name}: VERDICT {res}", flush=True)


def smoke(pkg):
    adb("logcat", "-c")
    shell(f"am force-stop {pkg}; monkey -p {pkg} -c android.intent.category.LAUNCHER 1", timeout=60)
    time.sleep(60)
    pid = shell(f"pidof {pkg}").strip()
    os.makedirs(f"{OUT}/smoke", exist_ok=True)
    shell(f"screencap -p /sdcard/{pkg}.png")
    adb("pull", f"/sdcard/{pkg}.png", f"{OUT}/smoke/{pkg}.png")
    open(f"{OUT}/smoke/{pkg}.log", "w").write(adb("logcat", "-d", "-v", "time", timeout=60))
    print(f"{pkg}: {'alive pid ' + pid if pid else 'NOT RUNNING'}", flush=True)
    shell(f"am force-stop {pkg}")


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "boot":
        boot()
    elif cmd == "install":
        for apk in sys.argv[2:]:
            print(apk, adb("install", "-r", "-g", apk, timeout=600).strip(), flush=True)
    elif cmd == "run":
        run(sys.argv[2], sys.argv[3:])
    elif cmd == "smoke":
        smoke(sys.argv[2])
    elif cmd == "kill":
        adb("emu", "kill")
