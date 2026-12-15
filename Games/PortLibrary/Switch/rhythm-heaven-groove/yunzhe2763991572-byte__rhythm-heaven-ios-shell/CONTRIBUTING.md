# Contributing

Submit source-only changes. Never attach game archives, executable game modules,
GameContent, fonts, shaders, filled IPAs, saves, console keys or signing credentials.
Describe a bug using a minimal redacted log excerpt rather than uploading whole folders.

Run `python tools/audit_source.py .` before submitting. Changes to runtime overlays must
update their SHA256 values in `overlays/overlay-manifest.json`; the original SHA256 must
match the pristine pinned upstream commit, not a modified local checkout.
Source or shader interface changes may require new local content; do not assume existing
prepared content remains compatible merely because the shell builds.

The manual shell workflow builds without game inputs and checks the empty startup UI.
A build or simulator pass is not proof of physical-device gameplay. State the actual
validation performed and keep any private game tests outside the public repository.
