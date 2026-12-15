# Third-Party Notices

This file records the notices for third-party files tracked in this repository, third-party template structures reproduced in `src/`, and third-party libraries built into Open Blood Money releases.

## Tracked third-party assets

### Barlow fonts

Files: `port/launcher/assets/Barlow-Medium.ttf`, `port/launcher/assets/BarlowCondensed-SemiBold.ttf`, `port/launcher/assets/BarlowCondensed-Bold.ttf`.

Copyright 2017 The Barlow Project Authors (https://github.com/jpt/barlow). Licensed under the SIL Open Font License, Version 1.1. The full licence text is in [`port/launcher/assets/Barlow-OFL.txt`](port/launcher/assets/Barlow-OFL.txt).

### Inter fonts

Files: `port/launcher/assets/Inter-Medium.ttf`, `port/launcher/assets/Inter-Bold.ttf`, `port/launcher/assets/InterDisplay-Black.ttf`.

Copyright (c) 2016 The Inter Project Authors (https://github.com/rsms/inter). Licensed under the SIL Open Font License, Version 1.1. The full licence text is in [`port/launcher/assets/Inter-OFL.txt`](port/launcher/assets/Inter-OFL.txt).

## Reconstructed STLport template headers

Files: `src/common/zstl/` and `src/libraries/STLport-4.6.1/`.

The original PlayStation 2 executable compiled against STLport 4.6.1. To match the original binary layout and template instantiations, `src/common/zstl/` and `src/libraries/STLport-4.6.1/` reproduce STLport template structures and internal names (such as `_String_base`, `_Rb_tree_node_base`, `_Rb_global`, `_Nonconst_traits`, `__type_traits`, and `__copy_trivial`). The STLport, SGI, and Hewlett-Packard notices are reproduced below:

```text
Copyright (c) 1994
Hewlett-Packard Company

Permission to use, copy, modify, distribute and sell this software
and its documentation for any purpose is hereby granted without fee,
provided that the above copyright notice appear in all copies and
that both that copyright notice and this permission notice appear
in supporting documentation.  Hewlett-Packard Company makes no
representations about the suitability of this software for any
purpose.  It is provided "as is" without express or implied warranty.

Copyright (c) 1996,1997
Silicon Graphics Computer Systems, Inc.

Permission to use, copy, modify, distribute and sell this software
and its documentation for any purpose is hereby granted without fee,
provided that the above copyright notice appear in all copies and
that both that copyright notice and this permission notice appear
in supporting documentation.  Silicon Graphics makes no
representations about the suitability of this software for any
purpose.  It is provided "as is" without express or implied warranty.

Copyright (c) 1997
Moscow Center for SPARC Technology

Permission to use, copy, modify, distribute and sell this software
and its documentation for any purpose is hereby granted without fee,
provided that the above copyright notice appear in all copies and
that both that copyright notice and this permission notice appear
in supporting documentation.  Moscow Center for SPARC Technology makes no
representations about the suitability of this software for any
purpose.  It is provided "as is" without express or implied warranty.

Copyright (c) 1999-2003
Boris Fomitchev

This material is provided "as is", with absolutely no warranty expressed
or implied. Any use is at your own risk.

Permission to use or copy this software for any purpose is hereby granted
without fee, provided the above notices are retained on all copies.
Permission to modify the code and to distribute modified code is granted,
provided the above notices are retained, and a notice that the code was
modified is included with the above copyright notice.
```

## Libraries built into releases

The port setup scripts (`tools/port/setup_port.py`, `tools/port/build_mobile.py`) download pinned third-party libraries defined in `port/port.json` into the untracked `tools/third_party/port/` directory. Release packages ship the full licence text for each of these libraries in `licences/` (`assets/licences/` in the Android APK, `OpenBloodMoney.app/licences/` in the iOS IPA):

- **SDL3** (`3.4.18`): zlib License.
- **Dear ImGui** (`1.93.0`): MIT License.
- **Lua** (`5.5.1`): MIT License.
- **astc-encoder** (`5.7.1`, Arm Limited): Apache License 2.0. It converts textures for phone GPUs that read ASTC but not the PC version's DXT (the texture cache).
- **zlib** (`1.3.1`) and **minizip** (`contrib/minizip` from zlib `1.3.1`): zlib License.
- **FFmpeg** (`9.0.2`, `libavformat`, `libavcodec`, `libswscale`, `libavutil`): GNU Lesser General Public License, version 2.1 or later (LGPL 2.1+).

The build-time tools also pinned in `port/port.json` (DirectX Shader Compiler, SPIRV-Cross under the Apache License 2.0, zig, CMake, and Ninja) are invoked during builds and are not linked into release binaries.
