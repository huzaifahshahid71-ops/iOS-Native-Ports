# 节奏天国 iOS 空壳

本项目公开**不含游戏内容的 IPA 空壳、宿主兼容层源码和本地填充工具**。
公开仓库和 Release 不提供可直接玩的完整游戏包，也不会下载游戏。

[下载空壳](https://github.com/yunzhe2763991572-byte/rhythm-heaven-ios-shell/releases) ·
[无 Xcode / Windows 使用说明](docs/NO_XCODE.zh-CN.md) · [English](README.md)

## 空壳里有什么

- MIT 许可的运行宿主、图形/音频/文件服务兼容代码。
- 已优化的触控界面：放大的方向键和 A 键，隐藏触屏肩键；保留实体手柄支持。
- 源码生成的通用图标、缺少内容提示界面和校验清单。

空壳**不含游戏程序、RomFS、游戏着色器、游戏字体、原作图片或图标、密钥、存档**。
完整 IPA 中的游戏程序也被排除；仅删掉资源目录不构成纯空壳。

## 怎么用

当前本地工具接受自己已经构建好的、受支持的《节奏天国 奇迹之星》1.0.0 完整 IPA。
使用 Python 3.11 或更高版本，全部操作在自己的电脑上完成：

```powershell
python tools/export_local_content.py --source-ipa "D:\MyPrivateBuild\full.ipa" --output "D:\MyPrivateBuild\GameContent"
python tools/pack_shell.py --shell "D:\MyPrivateBuild\RhythmHeaven-shell.ipa" --content "D:\MyPrivateBuild\GameContent" --output "D:\MyPrivateBuild\filled-local.ipa"
```

然后用自己的安装工具签名并安装填充后的 IPA。**不能先装空壳，再只传 data 来补齐游戏程序。**
该工具尚未实现原始 NSP/NSZ/XCI 到 IPA 的完整 Windows 转换流程，不适用于任意 Switch 游戏。
输入版本、目录、存档备份及限制见 [游戏文件说明](docs/GAME_FILES.zh-CN.md) 和
[本地填充说明](docs/LOCAL_PACK.zh-CN.md)。

## 构建与验证

手动运行 Actions 中的 `Build content-free iOS shell`。流程只读取公开源码和固定版本的
开源运行库，编译 iOS 26 及以上的未签名空壳。发布前检查 ZIP 文件白名单、文件摘要、
可执行文件中的游戏模块段，并在 iOS 模拟器验证实际缺少内容提示界面。

本地导出和填充会核验模块版本及所有文件摘要；这不能代替真机测试。
**独立 Guest 填充方式与先前完整包的程序布局不同，仍需本地签名后真机验证。**
原先正常运行的完整包请保留，备份手机存档后再测试。

## 内容边界与来源

目录与发布方式参考 [D2R Mobile](https://github.com/jhaizhou-ops/d2r-mobile)：公开兼容层和
空壳，游戏内容由用户在本地准备。本项目保留运行库和工具的 MIT 许可及来源说明。
公开接口元数据见 [DERIVED.md](docs/DERIVED.md)，依赖来源见 [NOTICE.md](NOTICE.md)。

不要向源码、Release、Actions、Issue 或 PR 上传完整 IPA、GameContent、原始游戏文件、
游戏程序、着色器、贴图、字体、密钥或存档。参见 [内容政策](docs/CONTENT_POLICY.md) 和
[贡献说明](CONTRIBUTING.md)。Nintendo 未参与或认可本项目。
