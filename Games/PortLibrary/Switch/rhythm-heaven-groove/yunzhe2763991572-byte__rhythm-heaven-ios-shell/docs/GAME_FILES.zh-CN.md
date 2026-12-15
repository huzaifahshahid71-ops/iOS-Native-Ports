# 游戏内容与本地文件

本项目仅公开宿主源码、空壳和本地工具。仓库、Release 和 Actions 都不提供游戏内容。
请只使用自己有权使用的游戏文件；不要提交或分享含游戏内容的安装包。

## 当前本地工具需要什么

当前公开工具接受自己已构建好的、受支持的 1.0.0 完整 IPA，随后在本机导出准备目录，
再填充空壳。模块构建 ID 和着色器链见 [本地填充说明](LOCAL_PACK.zh-CN.md)。
只持有原始 XCI、NSP 或 NSZ，尚不能使用这个版本的公开工具完成全部准备工作。
本项目没有提供原始游戏包到完整 IPA 的 Windows 一键转换流程。

准备目录中的 `Guest.framework` 包含游戏程序；`romfs`、`msl` 和游戏字体等也属于本地内容。
这些目录不能上传 GitHub，即使它们是工具从原始文件生成的也一样。
完整游戏内容必须在电脑本地填入 IPA，然后再签名安装；只向已安装空壳复制 data 不够。

## 文件放置

源码与私人内容应分开，例如：

```text
D:\RhythmShell\source\                 公开源码
D:\MyPrivateBuild\RhythmHeaven-shell.ipa 空壳
D:\MyPrivateBuild\full.ipa              自己原有的完整包，保留备份
D:\MyPrivateBuild\GameContent\          本地导出的程序和资源，不上传
D:\MyPrivateBuild\filled-local.ipa      本地填充产物，不上传
```

本地填充工具不需要读取 `prod.keys` 或 `title.keys`。不要把密钥放进仓库、IPA 或故障附件。
原始游戏文件不应覆盖或删除。更换手机上的应用前，备份 `Documents/save` 和 `save.work`。

## 已验证的范围

- 空壳从源码构建，不读取游戏输入；发布前检查文件清单和可执行文件的游戏模块段。
- 空壳提示界面由 iOS 模拟器验证，不代表完整游戏已通过真机验证。
- 本地导出与填充检查程序段、资源摘要和 ZIP 完整性。
- 独立 Guest 的填充版本仍需要用户完成本地签名与真机测试；已正常运行的原完整包应继续保留。

目录组织和“公开工具与空壳、游戏内容由用户本地准备”的方式参考
[D2R Mobile](https://github.com/jhaizhou-ops/d2r-mobile)。两个项目的资源格式不同，
本项目没有 D2R 的 18 个 `.data` 文件流程，不能套用其资源数量或设备兼容性结论。
