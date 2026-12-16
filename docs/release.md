# 发布

[Build](../.github/workflows/build.yml) 在分支推送和 Pull Request 时并行构建 Web、未签名的 Android APK、Windows x64 和 Linux x86_64。日常构建不使用签名密钥，不上传安装包。

[Release Draft](../.github/workflows/release.yml) 由维护者在 `main` 分支手动运行。四个平台从同一次提交构建。Android 任务使用仓库机密签名，各任务将打包结果临时保留一天。全部成功后，由 GitHub Actions 创建含四个平台成品和独立全开档 ZIP 的草稿。只有创建草稿的任务申请仓库写权限。

两个工作流都调用[练习目录核验](../.github/workflows/training.yml)。Linux 上的无窗口工具先检查仓库内的入口，再从游戏逻辑重新生成目录并逐字节比对。任一环节失败都会阻止创建草稿。复现命令见[练习目录](build.md#练习目录)。

## 发布前核对

- 修改过战斗或录像路径时，按[验证边界](architecture.md#验证边界)核对逻辑、数值和录像。
- 使用[打包脚本](../package.py)构建四端成品，核对[交付文件](build.md#交付文件)。解压后应能手动导入全开档，新建游戏数据时仍从正常进度开始。
- 确认压缩包没有原版 DXA、个人录像、个人存档、签名材料和验证构建。

## 版本管理

[version.properties](../version.properties) 中的 `version` 是四个平台共用的版本号。准备一次正式发布时统一确定，日常提交、修复和重建同一草稿时沿用这个版本号。已发布的版本保留原标签和附件。

`versionCode` 是 Android 的安装序号。制作覆盖安装包时，沿用原包名和签名，并将安装序号设为高于上一正式包和同签名测试包的值。

## 首次配置

使用 [GitHub CLI](https://cli.github.com/) 登录具有仓库管理权限的账号。在仓库根目录用 PowerShell 将现有签名库和配置写入两个 Actions 仓库机密。配置文件中的 `storeFile` 应为 `thkkd-release.jks`。

```powershell
$keys = (Resolve-Path .\platforms\android\keystore).Path
[Convert]::ToBase64String([IO.File]::ReadAllBytes("$keys\thkkd-release.jks")) | gh secret set ANDROID_KEY_STORE
[Convert]::ToBase64String([IO.File]::ReadAllBytes("$keys\signing.properties")) | gh secret set ANDROID_KEY_PROPERTIES
```

在 Settings → Secrets and variables → Actions → Repository secrets 可查看这两个名称。创建草稿使用 GitHub 内置令牌，无需另配发布令牌。

## 发布新版本

1. 核对待发布版本和 Android 安装序号。将改动推送到 `main`，检查该提交的四个平台构建结果。
2. 在 GitHub 打开 Actions → Release Draft → Run workflow，选择 `main` 并运行。工作流给版本号加上前缀 `v` 作为标签名，无需提前打标签。
3. 构建成功后进入 Releases，打开草稿，核对版本和附件，编辑[发布说明](../.github/release-notes.md)。
4. 点击 **Publish release** 公开版本。需要稍后发布时点击 **Save draft**。

两个工作流共用 [Web](../.github/actions/build-web/action.yml)、[Android](../.github/actions/build-android/action.yml) 和 [桌面端](../.github/workflows/desktop.yml) 构建步骤。修复构建问题并推送后，查看新提交的 Build 结果。旧运行的 **Re-run jobs** 仍使用原提交。

[Web 启动检查](../.github/actions/build-web/test-launcher.ps1)会解压成品，通过 Windows 启动器请求页面、Worker 脚本、WebAssembly 模块和 `training.bin`，检查响应类型与长度。Linux 构建会在虚拟显示器上启动程序并退出。四端打包时会回读成品，逐字节核对练习目录及各包应含的全开档。原版资源、录像和个人存档只在本地验收时使用。

如需用新提交重新生成同版本的未发布草稿，先保留手写的发布说明，删除旧草稿，再从 `main` 运行 Release Draft。
