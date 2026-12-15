# Rhythm Heaven source-only shell

[中文说明](README.zh-CN.md) · [Downloads](https://github.com/yunzhe2763991572-byte/rhythm-heaven-ios-shell/releases)

This repository distributes a **content-free iOS host**, not a playable game.
The shell contains no game program, RomFS, translated game shaders, game fonts,
game artwork, console keys or saves. The host is rebuilt with `DM_SHELL`; deleting
only `romfs` from a full IPA is insufficient because a full build embeds the game
program in its executable.

## What is distributed

- MIT runtime patches and the enlarged touch controls, with physical-controller support.
- A source-only Actions workflow. It takes **no game archive or game-derived input**.
- `RhythmHeaven-shell.ipa`, with a generic icon and a missing-content screen.
- Offline packing tools. Generated game content and filled IPAs stay on your computer.

The pinned runtime is `seedds/nxnative` commit
`eefafeb45e951616a4c2eae9b8b86161cb0bab49`. The separate loader approach follows
[D2R Mobile](https://github.com/jhaizhou-ops/d2r-mobile). See LICENSE and NOTICE.md.
The public metadata boundary is documented in [DERIVED.md](docs/DERIVED.md).

## Use your own local content

**Fill the IPA on your computer before signing and installing it.** Installing the
empty shell and copying only data to the phone cannot add the signed game program.

This release's Windows-compatible tools accept **prepared content from your own
previously built supported full IPA**. They are not a universal NSP/NSZ converter,
and do not yet provide D2R's complete raw-game-to-IPA Windows workflow.

```powershell
python tools/export_local_content.py --source-ipa "D:\MyPrivateBuild\full.ipa" --output "D:\MyPrivateBuild\GameContent"
python tools/pack_shell.py --shell "D:\MyPrivateBuild\RhythmHeaven-shell.ipa" --content "D:\MyPrivateBuild\GameContent" --output "D:\MyPrivateBuild\filled-local.ipa"
```

Only the supported 1.0.0 program builds and shader chain are accepted. Exported
content must remain outside this source checkout. Sign the filled output locally;
back up Documents/save before replacing an installed copy. See
[local packing instructions](docs/LOCAL_PACK.zh-CN.md).

## Build and audit

Run the manual **Build content-free iOS shell** workflow. It checks out the pinned
runtime source, applies hash-checked source overlays, compiles an empty host, audits
the IPA member allowlist and Mach-O sections, then checks the actual empty startup
screen in an iOS simulator. No game inputs, console keys or paid signing identity
are needed by the workflow. Outputs are unsigned.

```text
python tools/audit_source.py .
python tools/audit_shell.py path/to/RhythmHeaven-shell.ipa
```

The filled dynamic-Guest package is a different executable layout from the owner's
previous all-in-one build and requires physical-device testing after local signing.
Do not treat a successful shell boot or a byte-preservation check as proof of game
playability. No full game package should be uploaded to Releases, Actions artifacts,
Issues or pull requests. See [content policy](docs/CONTENT_POLICY.md).

---

# 中文说明

本仓库只发布**不含游戏内容的 iOS 空壳和源码**，不发布可直接玩的完整游戏包。
空壳不含游戏程序、RomFS、游戏着色器、字体、原作图标、密钥或存档。
它采用暗黑 2 项目同类的独立 `Guest.framework` 装载方式；完整包里内嵌的游戏程序
也必须移除，仅删掉 RomFS 不够。

空壳使用本仓库绘制的通用图标。未填充时只显示准备内容的提示，不会下载游戏。
游戏程序和资源需在用户电脑本地准备、填充，再签名安装。**不能先安装空壳，再只复制 data 来补齐可执行程序。**

当前提供的 Windows 本地工具，以用户**自己已构建好的受支持完整 IPA**为准备内容来源，
不支持把任意 NSP/NSZ 一键转成 IPA，也尚未实现暗黑 2 项目完整的 Windows 原始文件处理流程。
上面的两条命令分别导出本地准备目录、填充空壳；输出目录必须放在源码仓库之外。
需要保留本地准备目录，之后重复填充不必重新导出。

空壳可自行运行手动 Actions 构建，流程只有源码，不需要上传游戏输入或密钥。
发布前会核查文件白名单、可执行文件中是否仍含游戏模块，并在 iOS 模拟器检查空壳提示界面。
本地填充后的独立 Guest 版本仍需签名后真机验证；原先已验证正常的完整包应保留备份。

**不要把填充后的 IPA、GameContent、游戏文件、密钥或存档上传到 GitHub。**
