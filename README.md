# 東方海恵堂　～ Marine Benefit

《東方海恵堂》的反编译与跨平台移植项目。

基于原版 Windows 程序逆向还原游戏逻辑，使用 C++17 实现，目前支持 Web、Android、Windows 和 Linux。

保留原版六面、Extra、Omniverse、九种机体和 60 Hz 游戏逻辑。支持高刷新率显示、触控操作、自定义按键、分段练习和按关播放录像。存档和录像可在四个平台间交换，原版八向 `.rpy` 录像可以直接播放。

[安装与操作](.github/release-notes.md) · [工程结构](docs/architecture.md) · [发布流程](docs/release.md)

## 还原与验证

游戏逻辑以 Replay 补丁版 1.5 为准，已通过 17 份原版录像基准及 45 份通关录像验证。

通关录像覆盖 Easy、Normal、Hard、Lunatic 和 Extra 的全部九种机体。补丁版与 WebAssembly 版本逐帧对照，共 4,289,518 个输入步及 8,444 个状态检查点一致。

## 构建

### Web

需要 Emscripten、CMake、Ninja、Node.js 和 Python 3。

```sh
node platforms/web/build.mjs
```

构建结果位于 `build/runtime/`，使用静态 HTTP 服务器运行。

### Android

需要 JDK 17、Android SDK、NDK 和 CMake。

```sh
cd platforms/android
./gradlew assembleDebug
```

在 Windows 上构建 Android 版时使用 `gradlew.bat`。

Windows 和 Linux 原生版的构建方法及各平台环境配置见 [构建文档](docs/build.md)。

## 游戏资源

运行游戏需要自行提供原版的 `dat.dxa` 和 `bgm.dxa`。四个平台均直接读取原包，无需原版 EXE。

首次启动时可以直接导入这两个文件，或导入包含它们的 ZIP 压缩包。Windows 版也可以将这两个文件放在 `THkkd.exe` 所在目录。

## 许可

项目自有源码采用 MIT 许可证。

《東方海恵堂》及其相关素材的权利归原作者所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。

第三方组件及其许可证见 [THIRD_PARTY.md](THIRD_PARTY.md)。
