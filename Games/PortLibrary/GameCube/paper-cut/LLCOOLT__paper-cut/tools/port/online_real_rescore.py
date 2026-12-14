#!/usr/bin/env python3
"""online_real.py's scoring again over a finished run's logs (after its patterns change): result.json rewritten.

usage: python tools/port/online_real_rescore.py OUT_DIR [OUT_DIR ...]
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import online_real  # noqa: E402


class Logged:
    def __init__(self, role, path, shots):
        self.role, self.log_path, self.shots, self.p = role, path, shots, None

    def text(self):
        try:
            with open(self.log_path, encoding="utf-8", errors="replace") as f:
                return f.read()
        except OSError:
            return ""


for out in sys.argv[1:]:
    with open(os.path.join(out, "result.json")) as f:
        old = json.load(f)
    a = type("A", (), {})()
    a.rtt, a.loss, a.relay_label = old.get("rtt"), old.get("loss"), old.get("relay")
    host = Logged("host", os.path.join(out, "host", "log.txt"), os.path.join(out, "host", "shots"))
    guest = Logged("guest", os.path.join(out, "guest", "log.txt"), os.path.join(out, "guest", "shots"))
    keep = {k: old[k] for k in ("started", "code_half_in_log", "code_on_clipboard", "host_ready_s", "ended_early",
                                "seconds", "exit_host", "exit_guest") if k in old}
    r = online_real.summarize(host, guest, a, keep)
    for k in ("exit_host", "exit_guest"):
        if k in old:
            r[k] = old[k]
    with open(os.path.join(out, "result.json"), "w") as f:
        json.dump(r, f, indent=1)
    print(out, json.dumps({k: v for k, v in r.items() if v not in (0, [], False, None)}))
