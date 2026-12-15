Confirmed local subtitle replacement prototype. See SUBTITLE-HANDOFF-0.4.txt.
Build with Python,Pillow,numpy. Supply your own512x128 PCSX2 font dump and a TTF via command-line arguments. Output is a4x DDS atlas; original geometry and GS-range alpha retained.
Noto Sans is an alternate font tested in-engine; its upstream font/license are included. I used local Arial; no Arial TTF is bundled. T/t still requires review. Do not claim a complete0.4 runtime release.

PROPORTIONAL FONT EXPERIMENT - M
Test M uses --preserve-proportions: each glyph is uniformly scaled to fit its existing ink rectangle, centered horizontally and aligned to its original bottom edge. Game spacing and UVs are unchanged. This is not a shared font baseline/metrics renderer; per-glyph scale may still differ. Native checkpoint capture passed at 3x through frame17200 with live4x DDS replacement loaded. Actual presentation WGSL rendered offscreen at frame15600, excluding overlays. The still comparison is not a clear improvement; repeated original outline remains rough. User has not approved M. I remains selected. Test launcher: outputs/video-comparison/M - proportional subtitles 3x.cmd. No normal install files were changed.
Next investigation: separate subtitle outline rendering and glyph sampling; native output-resolution/SDF text rendering is not yet implemented or verified.
