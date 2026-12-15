"""Hand-written changes to the lifted game code, per build (tools/builds.py), for the main module.

HOOKS:   {address: (expected instruction word, [jump targets], description)}: the runtime decides at that instruction
         (runtime/hle/hooks.c rt_hook) whether it runs, is skipped (1) or jumps to targets[k] (k + 2).
PATCHES: {address: function(module, address) -> C}: replaces one instruction with the returned C.
"""

HOOKS, PATCHES = {}, {}

MAIN = 0x7000000000  # (the main module's base on both platforms: Makefile MAC_BASE / IOS_BASE)


def _no_forced_16_9(m, a):
    # RenderDevice::SetForceGameContentAspectRatio(bool) +0xc: `and w9, w0, #1` - the flag it stores in
    # sbForceAspectRatio. Cutscenes set it (Lua RenderForce_16_by_9_AspectRatio) and the engine pillarboxes them to 16:9;
    # on a display wider than that (hle/mcsm.c mcsm_display_width) it stays off, so every shot fills the screen.
    return ('{ extern int mcsm_display_width(void); '
            'c->x[9] = mcsm_display_width() > 1280 ? 0 : (c->x[0] & 1); }  /* no forced 16:9 (patches_mcsm.py) */')


V100 = {
    'patches': {
        MAIN + 0x71EB44: _no_forced_16_9,
    },
}


def load(key):
    global HOOKS, PATCHES
    table = {'v100': V100}.get(key, {})
    HOOKS = table.get('hooks', {})
    PATCHES = table.get('patches', {})
    return HOOKS, PATCHES
