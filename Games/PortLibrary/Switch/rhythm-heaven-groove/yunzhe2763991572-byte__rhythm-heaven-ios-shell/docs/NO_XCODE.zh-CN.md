# Windows / 无 Xcode 的使用方式

下载公开 Release 中的 `RhythmHeaven-shell.ipa`，以及仓库的源码 ZIP。
安装 Python 3.11 或更高版本；本地工具只使用标准库，不需要 Apple SDK 或额外 Python 包。

**当前还需要自己已构建好的受支持完整 IPA。** 这个公开版本不能只凭原始 NSP/NSZ/XCI
在 Windows 上完成全部转换。输入要求和本地目录见 [游戏文件说明](GAME_FILES.zh-CN.md)。

1. 解压源码，在该目录打开终端。
2. 将自己的完整 IPA 和下载的空壳放在源码之外。
3. 按 [本地填充说明](LOCAL_PACK.zh-CN.md) 导出 GameContent、填充一个新的 IPA。
4. 用自己的安装工具签名并安装填充后的 IPA，包括其中的 Guest.framework。

空壳没有游戏程序和资源，单独安装只显示缺少内容的提示。填充不需要上传任何文件，
也不需要本地工具登录 GitHub。工具不会自行签名或安装手机应用。

独立 Guest 填充版本尚需用户真机验证。手机已有可用版本时先备份存档，并保留原完整 IPA。
