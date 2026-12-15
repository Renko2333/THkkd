# 東方海恵堂　～ Marine Benefit

《東方海恵堂》的反编译与跨平台移植项目。

基于原版 Windows 程序逆向还原游戏逻辑，使用 C++ 实现，目前支持 Web、Android、Windows 和 Linux。

保留原版六面、Extra、Omniverse、九种机体和正式进度规则。四个平台使用同一套游戏内菜单，支持高刷新率显示、触控、分段练习和分关录像。

## 操作

菜单中用方向键选择和调整，Z 确认，X 或 Esc 返回。触屏可滑动选择、轻点确认、双指轻点返回。战斗默认使用方向键移动、Z 射击、X 使用符卡、Shift 低速、Esc 暂停，暂停后按 R 重试。

在 `Option → 按键设置` 选择键盘或手柄，按 Z 后松键，再按要绑定的键。Esc 取消录入。重复绑定可确认交换。选择「完成」后在上一级选择「保存」。菜单导航键始终可用。

Windows 启动时可选择窗口、无边框全屏或独占全屏，默认以 960×720 窗口启动。关闭启动询问后，在 `Option → 画面设置` 重新开启。桌面端支持 F11 和 Alt+Enter 切换全屏。

## 练习和录像

`Practice Start` 沿用原版关卡解锁和 Matchless 设置。`Training` 直接开放所有难度、机体和挑战对象。选择段落及招式后可设定残机、符卡、火力、氧点、氢点。需要进泡的符卡从出泡准备阶段开始，手动重试恢复选定起点和初始资源。

`Replay` 分为 13 个本地槽位、导入的录像和导入入口。选择已到达的关卡后连续播放，按住 Ctrl、手柄右肩键或触屏「快进」可满速推进，暂停重试回到本次选择的起点。可在详情中导出单份录像。命名时用 BS 删除字符。

原版八向 `.rpy` 在导入时转换。进入 Replay 时发现本地旧录像，会询问是否先备份再转换。旧版扩展触控录像可保留和导出。新版录像包含分关状态和实际输入，使用改键或触控录制的录像可在四个平台间交换。

`Option → 存档管理` 可导入或导出进度、成绩和录像。Training、录像播放和转换均与正式成绩及解锁进度隔离。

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
