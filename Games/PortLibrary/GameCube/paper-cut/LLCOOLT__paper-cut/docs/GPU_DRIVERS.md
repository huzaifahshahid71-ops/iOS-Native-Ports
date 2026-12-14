# Your own GPU driver (Android, Adreno)

**Experimental.** On a phone or tablet with a Qualcomm **Adreno** GPU, Paper Cut can use a GPU driver package (for
example a Mesa **Turnip** build) instead of your device's own driver. A newer driver can fix glitches or run faster on some devices; it can also make things worse.
**It is at your own risk.**

Nothing is downloaded unless you ask: the list of drivers is fetched only when you open **Get drivers...**, and a
driver only when you pick it there. Either way the package is copied into Paper Cut's own private folder.

## Turning it on

1. Settings > Graphics: turn on **Custom GPU driver** (tagged Experimental; search "GPU driver" finds it).
2. Settings > Graphics > Loading and drivers > **GPU driver**, then either:
   - **Get drivers...**: a list of community Turnip drivers (see below). Pick one: it is downloaded, checked and
     added, or
   - **Import...**: pick a driver package you downloaded yourself, the `.zip` as you downloaded it. It must hold a
     `meta.json` and the driver's `.so` (the format driver packages for emulators use).
3. The new driver is picked. It is used from the **next start**: close Paper Cut and open it again.

## Get drivers...

The list shows the newest release files of these public projects on GitHub, read through GitHub's releases API
(`api.github.com`):

- [K11MCH1/AdrenoToolsDrivers](https://github.com/K11MCH1/AdrenoToolsDrivers): Turnip builds, the project most
  emulators point to.
- [MrPurple666/purple-turnip](https://github.com/MrPurple666/purple-turnip): Turnip builds of its own.

Each entry shows the file's name, its release, the date it was published, its size and the project it comes from.
Only Turnip `.zip` files (Mesa's open-source driver) from those projects' own releases are listed, at most 50 MB
each; copies of Qualcomm's own drivers that a project also posts are left out. A downloaded file goes through the
same checks as **Import...** before it is added. These are community builds made for emulators: they may not suit
every phone or tablet, and Paper Cut doesn't make or check what's inside them.

The list works with a touch, a controller or the keys: **Newer** and **Older** turn its pages, **Back** returns to
your drivers.

If GitHub can't be reached (no network), or it is limiting how often your network may ask (GitHub allows about 60
asks an hour from one network without an account), the list says so: try again later. A download that breaks off
can simply be picked again.

The list always has **System driver (default)**, your device's own. **Remove** deletes the picked package.

It is used only with Vulkan (Graphics API on Auto or Vulkan) and with Safe graphics off. On a GPU that isn't an
Adreno the row is greyed out and says why.

## If something goes wrong

- If Paper Cut stops while the driver starts, or the driver can't start the graphics, the next start goes back to
  your device's own driver by itself and tells you. That package is marked in the list and not used again until you
  pick it again.
- To go back by hand: pick **System driver (default)**, or turn **Custom GPU driver** off in Settings >
  Graphics. Either way your device's own driver is used from the next start.
- A driver that starts but draws a broken picture isn't caught by itself: pick **System driver (default)** (the
  settings page still opens: the touch controls' three-bar button, Start, or F1) and start again.
- If the picture freezes while the driver starts, close Paper Cut (swipe it away) and open it again: that start
  counts as the driver's failure, so it opens with your device's own driver.

Drivers are loaded with libadrenotools (BSD 2-Clause, see [THIRD_PARTY.md](THIRD_PARTY.md)).

## For testers

`TTYD_GPU_DRIVER_FEED` reads the release lists from this computer instead of GitHub: `file:<path>` or
`http://127.0.0.1:<port>/<path>`, with `{repo}` replaced by the project's `owner_repo` (saved lists:
`tests/port/gpu_driver_fixture/`). With it, a list's files may also be such local addresses (still a `.zip` with
"turnip" in its name). `TTYD_GPU_DRIVER_GET=list` opens the list at start; `=<n>` also downloads its n-th file.
`gpu_driver_test` checks the list reading and what may be offered.
