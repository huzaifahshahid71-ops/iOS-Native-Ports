from nso_asm import ADRP, B

rate = 'JoJo All-Star Battle R native 60 fps'

# The title's startup passes this getter's result to the engine's rate setter.
# The setter updates the UI rate and derives both the frame wait and the game
# step as 60 / rate. Match the caller too: mov w0, #30; ret is a common getter.
MATCH_CUTS = {'main': [
    {'name': rate, 'size': 8,
     'fingerprints': ['d8270115839ce26f8559dc569b6dc8e3bfb18c5974ca369ebb50b42c89c00422'],
     'called_by': {'size': size, 'fingerprints': [fingerprint], 'call': 0xfc},
     'cuts': [(0, 'c0038052', '80078052', 'Select 60 fps at startup')]}
    for size, fingerprint in (
        (0x1e8, '3dddf089b3ecdd83579414e63ea7bf0f48d28d20531c591897a753fbb511990f'),  # 1.0.0
        (0x1c8, '5d3bf32b2bdde1078e60217084c45db96730f78b22aec4fa264c2a24fecf0982'),  # 2.3.3
    )
]}


# Render size. The engine starts in one of its own display modes (1280x720 up to 3840x2160; the Switch's is 1920x1080): one leaf function turns the mode into a
# width (w9, stored at x0) and a height (w8, at x1), and the window, the render targets and the 2D layer's scale all follow from them. The stub at its two stores
# multiplies both by the host's render scale (state +0x10, DM_RENDER_SCALE), each rounded to a multiple of 8. 1.0, nothing written or NaN: the game's own size.
def render_size(ctx):
    here, emit = ctx.here, ctx.emit
    site = ctx.base + 0x140
    ctx.site(site, '09000079' '28000079' 'c0035fd6')   # strh w9,[x0]; strh w8,[x1]; ret
    start = here(); emit(ADRP(16, here(), ctx.state))
    for w in (0xbd401210,   # ldr s16,[x16,#0x10]   render scale
              0x1e2e1011,   # fmov s17,#1.0
              0x1e312200,   # fcmp s16,s17
              0x540001c0,   # b.eq store
              0x1e202208,   # fcmp s16,#0.0
              0x5400018d,   # b.le store            none written (or NaN)
              0x1e230131,   # ucvtf s17,w9
              0x1e230112,   # ucvtf s18,w8
              0x1e300a31,   # fmul s17,s17,s16
              0x1e300a52,   # fmul s18,s18,s16
              0x1e281013,   # fmov s19,#0.125
              0x1e330a31,   # fmul s17,s17,s19
              0x1e330a52,   # fmul s18,s18,s19
              0x1e200229,   # fcvtns w9,s17         width / 8
              0x1e200248,   # fcvtns w8,s18         height / 8
              0x531d7129,   # lsl w9,w9,#3
              0x531d7108,   # lsl w8,w8,#3
              0x79000009,   # store: strh w9,[x0]
              0x79000028,   # strh w8,[x1]
              0xd65f03c0):  # ret
        emit(w)
    ctx.put(site, [B(site, start)], "render size: the engine's display mode times the host's render scale (state +0x10)")
    ctx.render_scale = 1   # only lowers the size: above 1920x1080 the game has no window at start-up (nvnWindowAcquireTexture on a null window at 1.1, 2.3.3)


MATCH_FRAME_STEP = {'main': [
    {'name': "render size from the host's render scale", 'size': 0x14c,
     'fingerprints': ['4f5326b18c63a9bedcba945ebb4d70d8f9488a6e767219aeb209f87423e63bd4'],   # 2.3.3 main+0x6ea970
     'stub': render_size},
]}

BINDING = [
    {'what': rate, 'now': 'game', 'goal': 'game', 'purpose': 'frame rate',
     'checked': 'Startup caller, getter and native rate setter checked in 1.0.0 and 2.3.3',
     'why': 'The game chooses its own startup rate. The host already presents every refresh, and the engine setter supports 60.'},
    {'what': "render size from the host's render scale", 'now': 'game', 'goal': 'game', 'purpose': 'rendering',
     'checked': '2.3.3 main: one function of the fingerprint, called only by the display start-up',
     'why': "The engine's own display mode table sizes the window and every render target; the stub scales the mode the game picks."},
]
