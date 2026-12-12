# 构建与打包

除 Gradle 命令在 `platforms/android` 下执行外，其余命令都在仓库根目录执行。版本号和 Android 内部版本号来自 [version.properties](../version.properties)，共享编译目标和浮点选项见 [CMakeLists.txt](../CMakeLists.txt)。

## Web

安装 Node.js 24、Python 3.11 或更新版本、Emscripten SDK 6.0.9、CMake 3.31.6 和 Ninja。激活 SDK 并载入 `emsdk_env`，确认 `EMSDK` 指向 SDK 根目录，`cmake`、`ninja` 和 `emcc` 均在 PATH 中。

按 [Web 构建步骤](../README.md#web)安装依赖并编译。npm 根据[锁文件](../platforms/web/package-lock.json)校验 FFmpeg。再次编译时，依赖未变可直接运行 `node platforms/web/build.mjs`。

### 运行 Web 版

在 Windows 上执行 `python package.py web`，完整解压 `dist/` 中的 Web ZIP，双击 `启动游戏.cmd`。启动器通过系统自带的 Windows PowerShell 在 `http://127.0.0.1:38760/` 提供网页，关闭窗口即可停止服务。玩家无需安装开发工具。

部署到静态服务器时，将压缩包内 `web/` 的内容复制到站点目录。开发时也可以直接将 `build/runtime/` 作为站点目录。服务器应将 `.mjs` 作为 `text/javascript`、`.wasm` 作为 `application/wasm` 返回。

已有 DATA 的私有部署可以用 `?data=` 指定资源地址。未指定地址时优先使用导入缓存，其次读取同目录的 `thkkd.data`。构建会重建输出目录，请另外保存资源文件。

## Android

使用 JDK 17。在 Android Studio 的 SDK Manager 中安装 Android SDK Platform 34、Build Tools 34.0.0、NDK 28.2.13676358 和 CMake 3.31.6。将 `ANDROID_HOME` 指向 Android SDK 根目录，或在 `platforms/android/local.properties` 中设置 `sdk.dir`。

使用命令行安装时，先安装 Android SDK Command-line Tools。包名和 Windows PowerShell 命令见 [Android 构建步骤](../.github/actions/build-android/action.yml)。Linux 和 macOS 使用 `$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager`。

执行 [Android 构建步骤](../README.md#android)时，Gradle Wrapper 会准备 Gradle 发行包，Gradle 会解析 Android 插件及 [SDL3 源码依赖](../platforms/android/app/build.gradle)。SDL3 的 C++ 源码和 Java 绑定来自同一份经过 SHA-256 校验的官方归档。

### 正式构建

执行 `./gradlew assembleRelease`，APK 输出到 `app/build/outputs/apk/release/`。Windows 将 `./gradlew` 换为 `.\gradlew.bat`。正式签名使用 `THKKD_SIGNING_FILE` 指定的属性文件，默认读取仓库根目录下的 `platforms/android/keystore/signing.properties`。属性为 `storeFile`、`storePassword`、`keyAlias` 和 `keyPassword`。密钥文件的相对路径以属性文件所在目录为准。

## 离线构建

首次联网时完整构建一次目标平台和所需的构建类型，保留已安装的工具链和依赖缓存。Web 成品包含本地资源导入所需的 FFmpeg 模块，运行时无需访问 npm。

- Web 重新安装依赖时执行 `npm ci --prefix platforms/web --offline --ignore-scripts`。向其他机器迁移时，可先用 `npm cache add <本地包路径>` 导入和锁文件匹配的 `@ffmpeg/core` 原始 npm 压缩包。
- Android 在 `platforms/android` 目录执行 `./gradlew --offline assembleDebug`。使用本地 SDL3 官方 ZIP 时，将 `THKKD_SDL_ARCHIVE` 设为该文件的绝对路径。两种来源使用相同的校验值。

迁移 Android 构建环境时，在同一操作系统上安装相同版本的 JDK 和 SDK 工具。停止 Gradle 后，复制 Gradle 用户目录中的 `wrapper/dists/gradle-8.11.1-bin` 和 `caches/modules-2`，跳过锁文件和 `gc.properties`。将 `GRADLE_USER_HOME` 指向包含 `wrapper` 和 `caches` 的目录。Wrapper 首次启动需要本地发行包，`--offline` 只控制 Gradle 启动后的依赖解析。

## 交付文件

Web 与签名 APK 构建完成后，运行 `python package.py all` 将 Web 压缩包和签名 APK 写入 `dist/`。单独打包时使用 `python package.py web` 或 `python package.py android`。

要复现日常构建的未签名 APK，在 `platforms/android` 执行 `./gradlew assembleRelease -PunsignedRelease`，再回到仓库根目录执行 `python package.py android --unsigned`。
