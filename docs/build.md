# 构建与打包

除 Gradle 命令在 `platforms/android` 下执行外，其余命令都在仓库根目录执行。版本号和 Android 内部版本号来自 [version.properties](../version.properties)，共享编译目标和浮点选项见 [CMakeLists.txt](../CMakeLists.txt)。

## Web

安装 Node.js 24、Python 3.11 或更新版本、Emscripten SDK 6.0.9、CMake 3.31.6 和 Ninja。激活 SDK 并载入 `emsdk_env`，确认 `EMSDK` 指向 SDK 根目录，`cmake`、`ninja` 和 `emcc` 均在 PATH 中。

执行 [Web 构建命令](../README.md#web)。CMake 分别生成游戏、资源导入器和视频解码器，打包脚本将三个模块与网页文件写入 `build/runtime/`。视频在独立 Worker 中播放时解码。

### 运行 Web 版

在 Windows 上执行 `python package.py web`，完整解压 `dist/` 中的 Web ZIP，双击 `启动游戏.cmd`。启动器通过系统自带的 Windows PowerShell 在 `http://127.0.0.1:38760/` 提供网页，关闭窗口即可停止服务。玩家无需安装开发工具。

部署到静态服务器时，将压缩包内 `web/` 的内容复制到站点目录。开发时也可以直接将 `build/runtime/` 作为站点目录。服务器应将 `.mjs` 作为 `text/javascript`、`.wasm` 作为 `application/wasm` 返回。

已有 DATA 的私有部署可以用 `?data=` 指定资源地址。未指定地址时优先使用导入缓存，其次读取同目录的 `thkkd.data`。构建会重建输出目录，请另外保存资源文件。

运行 `node platforms/web/build.mjs --verify` 会在 `build/verification/` 生成带只读状态采样接口的独立构建。常规构建不提供该接口，打包脚本只接受常规构建。

## Android

使用 JDK 17。在 Android Studio 的 SDK Manager 中安装 Android SDK Platform 34、Build Tools 34.0.0、NDK 28.2.13676358 和 CMake 3.31.6。将 `ANDROID_HOME` 指向 Android SDK 根目录，或在 `platforms/android/local.properties` 中设置 `sdk.dir`。

使用命令行安装时，先安装 Android SDK Command-line Tools。包名和 Windows PowerShell 命令见 [Android 构建步骤](../.github/actions/build-android/action.yml)。Linux 和 macOS 使用 `$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager`。

执行 [Android 构建步骤](../README.md#android)时，Gradle Wrapper 会准备 Gradle 发行包，Gradle 会解析 Android 插件及 [SDL3 源码依赖](../platforms/android/app/build.gradle)。SDL3 的 C++ 源码和 Java 绑定来自同一份经过 SHA-256 校验的官方归档。

### 正式构建

执行 `./gradlew assembleRelease`，APK 输出到 `app/build/outputs/apk/release/`。Windows 将 `./gradlew` 换为 `.\gradlew.bat`。正式签名使用 `THKKD_SIGNING_FILE` 指定的属性文件，默认读取仓库根目录下的 `platforms/android/keystore/signing.properties`。属性为 `storeFile`、`storePassword`、`keyAlias` 和 `keyPassword`。密钥文件的相对路径以属性文件所在目录为准。

## Windows 和 Linux

两个原生版共用 SDL3、OpenGL 3.3、音频和视频后端。以下命令与 [CI](../.github/workflows/desktop.yml) 使用相同的构建预设。构建环境为 x86_64 Debian 12，Windows 上也可在 WSL 2 的 Debian 环境中执行。

安装 GCC、CMake、Ninja、GNU Make、NASM、Python 3 和 pkg-config。Linux 目标需要图形、窗口系统和音频开发库，Windows 目标需要 MinGW-w64 的 POSIX 线程版本。具体包名见 [Install build dependencies](../.github/workflows/desktop.yml)。CMake 会获取并编译 SDL3 和 FFmpeg，版本见[依赖清单](../third_party/versions.properties)。

### Linux x86_64

```sh
cmake --preset desktop
cmake --build --preset desktop --parallel 3
python3 package.py linux
```

直接运行 `build/desktop/bin/THkkd`，或解压 `dist/` 中的 tar.gz 后运行 `THkkd/THkkd`。发行包使用 glibc 2.36 和系统 OpenGL。支持 X11 和 Wayland，文件选择器使用桌面门户或 Zenity。

游戏内附带 Unifont。精简系统可安装 `fonts-noto-cjk` 以显示系统标题栏的中文。需要应用自行绘制窗口边框的 Wayland 桌面还需 libdecor 插件，Debian 可安装 `libdecor-0-plugin-1-cairo`。

### Windows x64

```sh
cmake --preset windows
cmake --build --preset windows --parallel 3
python3 package.py windows
```

将 `dist/` 中的 Windows ZIP 完整解压，在 Windows 上运行 `THkkd.exe`。单独复制可执行文件时需一并复制同目录下的 `resources/`。

### 本地运行

首次运行时可选择或拖入原版资源，也可将两个 DXA 路径或一个 ZIP 路径作为命令行参数。已安装资源后可以直接传入一个 `.rpy` 文件。

### 数据目录

Windows 默认使用 `THkkd.exe` 旁的 `data/`，请将程序解压到可写目录。首次启动时，如果 `data/` 不存在或为空，游戏会自动复制旧版 `%APPDATA%\THkkd` 中的 `assets/` 和 `saves/`，保留原件。已有便携数据时不会合并或覆盖。更新版本时请保留整个 `data/` 文件夹。

Linux 默认使用 `$XDG_DATA_HOME/THkkd/`，未设置 XDG 目录时使用 `~/.local/share/THkkd/`。两种桌面端都可以显式设置环境变量 `THKKD_DATA_HOME` 指定独立目录，指定后跳过自动迁移。Android 使用应用私有目录，Web 使用当前站点的浏览器存储。

桌面数据目录下的 `assets/` 包含解包后的 `dat/`、`bgm/` 和资源清单。`saves/` 存放进度、成绩及设置，其中 `controls.ini` 保存画面、触控与键位，`training.ini` 保存上次练习配置，`touch_layout.cfg` 保存触控布局。`saves/replay/` 存放本地录像，`saves/replay/import/` 存放导入的录像。仅在玩家选择备份转换后创建 `saves/replay-originals/`。

## 离线构建

Web 的视频解码库随源码提供。准备好 Emscripten SDK、Node.js、Python、CMake 和 Ninja 后可直接离线构建。需要更换媒体库时，参见[重建方法](../THIRD_PARTY.md#重建媒体库)。

Android 先联网构建一次所需的构建类型，保留工具链和依赖缓存。离线时在 `platforms/android` 目录执行 `./gradlew --offline assembleDebug`。使用本地 SDL3 官方 ZIP 时，将 `THKKD_SDL_ARCHIVE` 设为该文件的绝对路径。两种来源使用相同的校验值。

迁移 Android 构建环境时，在同一操作系统上安装相同版本的 JDK 和 SDK 工具。停止 Gradle 后，复制 Gradle 用户目录中的 `wrapper/dists/gradle-8.11.1-bin` 和 `caches/modules-2`，跳过锁文件和 `gc.properties`。将 `GRADLE_USER_HOME` 指向包含 `wrapper` 和 `caches` 的目录。Wrapper 首次启动需要本地发行包，`--offline` 只控制 Gradle 启动后的依赖解析。

桌面版可将 `THKKD_SDL_ARCHIVE` 和 `THKKD_FFMPEG_ARCHIVE` 分别设为本机 SDL3 源码 ZIP 和 FFmpeg 源码 tar.xz 的绝对路径。CMake 对本地文件和在线下载使用相同的校验值。

## 交付文件

[打包脚本](../package.py) 将成品写入 `dist/`。Web 用 `python package.py web`，Android 正式包用 `python package.py android`。桌面端命令见上文。四个构建目录齐全时可执行 `python package.py all`。

要复现日常构建的未签名 APK，在 `platforms/android` 执行 `./gradlew assembleRelease -PunsignedRelease`，再回到仓库根目录执行 `python package.py android --unsigned`。
