# 发布

[Build](../.github/workflows/build.yml) 在分支推送和 Pull Request 时并行构建 Web、未签名的 Android APK、Windows x64 和 Linux x86_64。日常构建不使用签名密钥，不上传安装包。

[Release Draft](../.github/workflows/release.yml) 由维护者在 `main` 分支手动运行。四个平台从同一次提交构建。Android 任务使用仓库机密签名，各任务将打包结果临时保留一天。全部成功后，由 GitHub Actions 创建含四个平台成品和独立全开档 ZIP 的草稿。只有创建草稿的任务申请仓库写权限。

两个工作流共用 [Web](../.github/actions/build-web/action.yml)、[Android](../.github/actions/build-android/action.yml) 和[桌面端](../.github/workflows/desktop.yml)构建步骤，并在 Linux 上[核验练习目录](../.github/workflows/training.yml)。生成的 `training.bin` 必须与仓库中的文件逐字节一致。本地复现方法见[练习目录](build.md#练习目录)。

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

## 发布前核对

[打包脚本](../package.py)会读取成品，核对练习目录、全开档及随包分发的附带文档。[Web 启动检查](../.github/actions/build-web/test-launcher.ps1)会解压 ZIP，运行 Windows 启动器，核对网页、脚本、WebAssembly 模块和 `training.bin` 的响应类型与长度。Linux 构建会在虚拟显示器上启动程序并退出。

原版资源、个人存档和录像仅用于本地验收。发布前检查成品，确保包内没有这些文件、签名密钥或验证构建。改动战斗逻辑或数学运算时，参见[验证边界](architecture.md#验证边界)。改动录像播放时，检查按关播放、暂停重试，以及播放结束后选择「从头开始」能否从所选关卡正常重播。

## 发布新版本

1. 核对待发布版本和 Android 安装序号。将改动推送到 `main`，检查该提交的四个平台构建结果。
2. 在 GitHub 打开 Actions → Release Draft → Run workflow，选择 `main` 并运行。工作流给版本号加上前缀 `v` 作为标签名，无需提前打标签。
3. 构建成功后进入 Releases，打开草稿，按[交付文件](build.md#交付文件)核对版本和五个附件，编辑[发布说明](../.github/release-notes.md)。
4. 点击 **Publish release** 公开版本。需要稍后发布时点击 **Save draft**。

修复构建问题并推送后，查看新提交的 Build 结果。旧运行的 **Re-run jobs** 仍使用原提交。

如需用新提交重新生成同版本的未发布草稿，先保留手写的发布说明，删除旧草稿，再从 `main` 运行 Release Draft。
