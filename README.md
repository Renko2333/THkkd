# 東方海恵堂　～ Marine Benefit

《東方海恵堂》的反编译与跨平台移植项目。

基于原版 Windows 程序逆向还原游戏逻辑，使用 C++17 实现，目前支持 Web、Android、Windows 和 Linux。

保留原版六面、Extra、Omniverse、九种机体和 60 Hz 游戏逻辑。支持高刷新率显示、触控操作、自定义按键、分段练习器和按关播放录像。存档和录像可在四个平台间交换，兼容原游戏rep补丁版replay。

分段练习器的功能设计与操作方式参考了[thprac](https://github.com/touhouworldcup/thprac)

[安装与操作](.github/release-notes.md) · [构建文档](docs/build.md) · [工程结构](docs/architecture.md) · [发布流程](docs/release.md)

## 游戏截图

<p align="center">
  <img src="docs/screenshots/menu.png" alt="主菜单" width="49%">
  <img src="docs/screenshots/battle.png" alt="弹幕战斗" width="49%">
  <br>
  <img src="docs/screenshots/training.png" alt="分段练习器" width="49%">
  <img src="docs/screenshots/option.png" alt="游戏设置" width="49%">
</p>

## 还原与验证

游戏逻辑已通过 17 份原版录像基准及 45 份通关录像验证。

通关录像覆盖 Easy、Normal、Hard、Lunatic 和 Extra 的全部九种机体。原版程序与 WebAssembly 版本逐帧对照，共 4,289,518 个输入步及 8,444 个状态检查点一致。

## 游戏资源

运行游戏需要自行提供原版的 `dat.dxa` 和 `bgm.dxa`，首次启动时可以直接导入这两个文件。

[附带文档](附带文档/)收录了原作的背景故事、角色设定、系统说明和制作人员等资料。

## 许可

本项目是《東方海恵堂》的非官方移植。[MIT 许可证](LICENSE) 仅适用于本项目的自有源码。

《東方海恵堂》是东方 Project 的二次创作。原版程序、游戏数据、图像、音乐、音效、视频和文本等内容的著作权均归各自的原作者所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。

第三方组件及其许可证见 [THIRD_PARTY.md](THIRD_PARTY.md)。
