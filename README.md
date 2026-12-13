# 東方海恵堂　～ Marine Benefit

《東方海恵堂》的反编译与跨平台移植项目。

基于原版 Windows 程序逆向还原游戏逻辑，使用 C++ 实现，目前支持 Web、Android、Windows 和 Linux。

保留原版六面、Extra、Omniverse、九种机体、存档及录像系统。在维持原版 60 Hz 游戏逻辑的基础上，支持高刷新率显示和触控操作。

## 还原与验证

游戏逻辑已通过 17 份原版录像基准及 45 份通关录像验证。

通关录像覆盖 Easy、Normal、Hard、Lunatic 和 Extra 的全部九种机体。原版程序与 WebAssembly 版本逐帧对照，共 4,289,518 个输入步及 8,444 个状态检查点一致。

## 构建

### Web

需要 Emscripten、CMake、Ninja 和 Node.js。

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

运行游戏需要自行提供原版的 `dat.dxa` 和 `bgm.dxa`。

首次启动时可以直接导入这两个文件，或导入包含它们的 ZIP 压缩包。

## 许可

项目自有源码采用 MIT 许可证。

《東方海恵堂》及其相关素材的权利归原作者所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。

第三方组件及其许可证见 [THIRD_PARTY.md](THIRD_PARTY.md)。
