# 发布

[Build](../.github/workflows/build.yml) 在分支推送和 Pull Request 时并行构建 Web 与未签名的 Android APK。Web 构建在 Windows 上解压成品，启动本地服务，检查首页、脚本和 WebAssembly 文件的响应。日常构建不读取签名密钥，也不上传安装包。

[Release Draft](../.github/workflows/release.yml) 由维护者在 `main` 分支手动运行。它读取本次运行对应提交的 [version.properties](../version.properties)，重新构建两个平台，将正式签名的 APK 和 Web ZIP 上传到同一份草稿。

## 首次配置

使用 [GitHub CLI](https://cli.github.com/) 登录具有仓库管理权限的账号。在仓库根目录用 PowerShell 将现有签名库和配置写入两个 Actions 仓库机密。配置文件中的 `storeFile` 应为 `thkkd-release.jks`。

```powershell
$keys = (Resolve-Path .\platforms\android\keystore).Path
[Convert]::ToBase64String([IO.File]::ReadAllBytes("$keys\thkkd-release.jks")) | gh secret set ANDROID_KEY_STORE
[Convert]::ToBase64String([IO.File]::ReadAllBytes("$keys\signing.properties")) | gh secret set ANDROID_KEY_PROPERTIES
```

在 Settings → Secrets and variables → Actions → Repository secrets 可查看这两个名称。创建草稿使用 GitHub 内置令牌，无需另配发布令牌。

## 发布新版本

1. 确认 `version` 是待发布的版本号，更新已有版本时递增 `versionCode`。将改动推送到 `main`，检查该提交的 Web 和 Android 构建结果。
2. 在 GitHub 打开 Actions → Release Draft → Run workflow，选择 `main` 并运行。版本号 `1.1.0` 对应标签 `v1.1.0`，无需提前打标签。
3. 构建成功后进入 Releases，打开草稿，核对版本和两个附件，编辑[发布说明](../.github/release-notes.md)。
4. 点击 **Publish release** 公开版本。需要稍后发布时点击 **Save draft**。

两个工作流共用 [Web](../.github/actions/build-web/action.yml) 和 [Android](../.github/actions/build-android/action.yml) 构建步骤。修复构建问题并推送后，查看新提交的 Build 结果。旧运行的 **Re-run jobs** 仍使用原提交。

如需用新提交重新生成同版本的未发布草稿，先保留手写的发布说明，删除旧草稿，再从 `main` 运行 Release Draft。
