# 构建与打包

除 Gradle 命令在 `platforms/android` 下执行外，其余命令都在仓库根目录执行。版本号和 Android 内部版本号来自 [version.properties](../version.properties)，共享编译目标和浮点选项见 [CMakeLists.txt](../CMakeLists.txt)。

## Web

安装 Node.js 24、Python 3.11 或更新版本、Emscripten SDK 6.0.9、CMake 3.31.6 和 Ninja。激活 SDK 并载入 `emsdk_env`，确认 `EMSDK` 指向 SDK 根目录，`cmake`、`ninja` 和 `emcc` 均在 PATH 中。

```sh
node platforms/web/build.mjs
```

CMake 分别生成游戏、资源导入器和视频解码器。[构建脚本](../platforms/web/build.mjs)会重新创建 `build/runtime/`，写入三个模块、网页文件、字体和练习数据。

### 运行 Web 版

在 Windows 上执行 `python package.py web`，完整解压 `dist/` 中的 Web ZIP，双击 `启动游戏.cmd`。启动器通过系统自带的 Windows PowerShell 在 `http://127.0.0.1:38760/` 提供网页，关闭窗口即可停止服务。玩家无需安装开发工具。

部署到静态服务器时，将压缩包内 `web/` 的内容复制到站点目录。开发时也可以直接将 `build/runtime/` 作为站点目录。服务器应将 `.mjs` 作为 `text/javascript`、`.wasm` 作为 `application/wasm`、`.bin` 作为 `application/octet-stream` 返回。

运行 `node platforms/web/build.mjs --verify` 会在 `build/verification/` 生成带只读状态采样接口的独立构建。常规构建不提供该接口，打包脚本只接受常规构建。

## Android

使用 JDK 17。在 Android Studio 的 SDK Manager 中安装 Android SDK Platform 34、Build Tools 34.0.0、NDK 28.2.13676358 和 CMake 3.31.6。将 `ANDROID_HOME` 指向 Android SDK 根目录，或在 `platforms/android/local.properties` 中设置 `sdk.dir`。

使用命令行安装时，先安装 Android SDK Command-line Tools。包名和 Windows PowerShell 命令见 [Android 构建步骤](../.github/actions/build-android/action.yml)。Linux 和 macOS 使用 `$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager`。

在仓库根目录执行以下命令构建调试版。Windows 使用 `.\gradlew.bat` 代替 `./gradlew`。

```sh
cd platforms/android
./gradlew assembleDebug
```

调试包位于 `app/build/outputs/apk/debug/app-debug.apk`。首次构建会下载 Gradle、Android 插件和 [SDL3 源码](../platforms/android/app/build.gradle)。SDL3 的 C++ 源码和 Java 绑定来自同一份经过 SHA-256 校验的官方归档。

### 正式构建

执行 `./gradlew assembleRelease`，APK 输出到 `app/build/outputs/apk/release/`。正式签名使用 `THKKD_SIGNING_FILE` 指定的属性文件，默认读取仓库根目录下的 `platforms/android/keystore/signing.properties`。属性为 `storeFile`、`storePassword`、`keyAlias` 和 `keyPassword`。密钥文件的相对路径以属性文件所在目录为准。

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

首次运行时可选择或拖入原版资源，也可将两个 DXA 路径或一个 ZIP 路径作为命令行参数。导入资源后，可在启动时传入一个 `.rpy` 文件，也可在菜单中把录像拖进窗口，打开录像详情。

## 数据目录

| 平台 | 数据位置 |
| --- | --- |
| Windows | 默认与 `THkkd.exe` 同目录，请解压到可写目录 |
| Linux | `$XDG_DATA_HOME/THkkd/`，未设置时为 `~/.local/share/THkkd/` |
| Android | 应用私有目录 `files/`。使用游戏内的存档管理交换文件 |
| Web | 按浏览器和站点保存。IndexedDB 存放两个原包、存档、录像和设置，localStorage 存放触控布局 |

Windows 和 Linux 可通过环境变量 `THKKD_DATA_HOME` 指定数据目录。以下路径均相对于各平台的数据目录。

| 内容 | Windows | Linux 和 Android |
| --- | --- | --- |
| 原版资源 | `dat.dxa`、`bgm.dxa` | `assets/dat.dxa`、`assets/bgm.dxa` |
| 进度、成绩和游戏选项 | `scorethkkd.dat` | `saves/scorethkkd.dat` |
| 画面、触控和键位设置 | `controls.ini` | `saves/controls.ini` |
| 上次使用的练习参数 | `training.ini` | `saves/training.ini` |
| 自定义触控布局 | `touch_layout.cfg` | `saves/touch_layout.cfg` |
| 本地录像 | `replay/` | `saves/replay/` |
| 导入的录像 | `replay/import/` | `saves/replay/import/` |

游戏内导出的 ZIP 包含进度文件和有效录像。改键、触控布局和练习参数单独保存在本机。全开档的导入方法见[存档和全开档](../.github/release-notes.md#存档和全开档)。

## 练习目录

常规构建直接使用仓库中的 [resources/training.bin](../resources/training.bin)。修改关卡入口、战斗初始化或[起点字段](../src/game/replay/StateFields.hpp)时，用本机 C++17 编译器、CMake 和 Ninja 构建[离线生成工具](../tools/training/Generate.cpp)。Windows 可在 Visual Studio 的 x64 开发者终端执行。该目标使用无窗口后端，无需 DXA、原版 EXE、SDL3 或 FFmpeg。

```sh
cmake -S . -B build/training -G Ninja -DCMAKE_BUILD_TYPE=Release -DTHKKD_TRAINING_TOOLS=ON
cmake --build build/training --target training-catalog --parallel 3
./build/training/tools/training/training-catalog --verify resources/training.bin
```

重新生成时先输出到构建目录。工具按难度、机体和路线推进，沿途提取入口，完整验证成功后才写文件。

```sh
./build/training/tools/training/training-catalog build/training/training.bin
cmake -E compare_files resources/training.bin build/training/training.bin
```

练习目录包含 297 条路线上的 3,087 个入口。工具核对初始资源、符卡和重试状态，检查上一阶段是否有残留物。对其中 234 个需要进泡的入口，还会检查泡外等待、暂停重试和进泡后发动的符卡。

相同规则和数据应得到逐字节一致的文件。`compare_files` 在内容不同时返回非零状态。确有预期的入口或协议变动时，核对差异后用 `cmake -E copy build/training/training.bin resources/training.bin` 更新仓库文件，并用 `--verify` 再核验一次。

## 离线构建

Web 的视频解码库随源码提供。准备好 Emscripten SDK、Node.js、Python、CMake 和 Ninja 后可直接离线构建。需要更换媒体库时，参见[重建方法](../THIRD_PARTY.md#重建媒体库)。

Android 先联网构建一次所需的构建类型，保留工具链和依赖缓存。离线时在 `platforms/android` 目录执行 `./gradlew --offline assembleDebug`。使用本地 SDL3 官方 ZIP 时，将 `THKKD_SDL_ARCHIVE` 设为该文件的绝对路径。两种来源使用相同的校验值。

迁移 Android 构建环境时，在同一操作系统上安装相同版本的 JDK 和 SDK 工具。停止 Gradle 后，复制 Gradle 用户目录中的 `wrapper/dists/gradle-8.11.1-bin` 和 `caches/modules-2`，跳过锁文件和 `gc.properties`。将 `GRADLE_USER_HOME` 指向包含 `wrapper` 和 `caches` 的目录。Wrapper 首次启动需要本地发行包，`--offline` 只控制 Gradle 启动后的依赖解析。

桌面版可将 `THKKD_SDL_ARCHIVE` 和 `THKKD_FFMPEG_ARCHIVE` 分别设为本机 SDL3 源码 ZIP 和 FFmpeg 源码 tar.xz 的绝对路径。CMake 对本地文件和在线下载使用相同的校验值。

## 交付文件

发布附件包括 Windows ZIP、Linux tar.gz、Web ZIP、Android arm64 APK 和 `*-FullUnlock.zip`。Windows、Linux 和 Web 压缩包将 [附带文档](../附带文档/) 和 [全开档](../全开档/scorethkkd.dat) 放在独立的 `附带文档/` 和 `全开档/` 目录中。Android 打包时会同时生成独立的全开档 ZIP。

[打包脚本](../package.py) 将成品写入 `dist/`。Web 用 `python package.py web`，Android 正式包用 `python package.py android`。桌面端命令见上文。四个构建目录齐全时可执行 `python package.py all`。

要复现日常构建的未签名 APK，在 `platforms/android` 执行 `./gradlew assembleRelease -PunsignedRelease`，再回到仓库根目录执行 `python package.py android --unsigned`。
