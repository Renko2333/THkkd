# 工程结构与确定性

四个平台共用 C++17 代码。战斗以 Replay 补丁版 1.5 的实际行为为准。原程序、采样数据和逆向工具只在独立对照时使用。

## 源码索引

| 要修改的内容 | 入口 |
| --- | --- |
| 游戏启动、切换场景和快进 | [GameRunner.cpp](../src/game/session/GameRunner.cpp) |
| 开局、录像、练习、暂停重试 | [Session.cpp](../src/game/session/Session.cpp)、[Start.cpp](../src/game/session/Start.cpp)、[Pause.cpp](../src/game/menu/Pause.cpp) |
| 动作映射及触控 | [Bindings.hpp](../src/game/input/Bindings.hpp)、[DirectInput.hpp](../src/game/input/DirectInput.hpp)、[TouchControls.cpp](../src/game/input/TouchControls.cpp) |
| 菜单逻辑、界面和录像列表 | [Menu.cpp](../src/game/menu/Menu.cpp)、[MenuRenderer.cpp](../src/game/menu/MenuRenderer.cpp)、[Library.cpp](../src/game/menu/Library.cpp) |
| 战斗规则和关卡脚本 | [BattleWorld.hpp](../src/simulation/BattleWorld.hpp)、[BattleStep.cpp](../src/simulation/BattleStep.cpp)、[stages/](../src/simulation/stages/) |
| 战斗画面、HUD、音乐 | [GameplayRenderer.cpp](../src/presentation/render/GameplayRenderer.cpp)、[hud/](../src/presentation/hud/)、[audio/](../src/presentation/audio/) |
| 原包、图像和视频 | [archive/](../src/resources/archive/)、[image/](../src/resources/image/)、[video/](../src/resources/video/) |
| 文件、进度和选项 | [storage/](../src/storage/)、[progression/](../src/game/progression/) |
| 窗口、设备和宿主接口 | [PlatformBackend.hpp](../src/game/session/PlatformBackend.hpp)、[native/](../src/native/)、[platforms/](../platforms/) |

## 一局游戏

[RunSpec](../src/game/session/Run.hpp) 描述模式、机体、关卡和初始参数。输入来源与游戏模式分开，播放录像时仍执行这局游戏原有的模式规则。[GameSession](../src/game/session/Session.hpp) 持有本局状态、输入轨迹和各起点，负责开局、定位、重试和退出。退出 `Training` 或结束录像播放时，恢复进入前的进度和平台随机种子。

[GameState](../src/game/session/GameState.hpp) 在 `BattleWorld` 的基础上保存场景、暂停、进度、音频和资源引用。模拟层只访问战斗所需的数据，通过 [BattleEvents](../src/simulation/BattleActions.hpp) 发出表现和流程请求。窗口、文件和解码设备由宿主负责。

## 帧顺序

每秒推进 60 个逻辑帧。实时键位在设置生效时完成映射，触控直接产生同一组菜单与战斗动作。[Frame.cpp](../src/game/session/Frame.cpp) 选择本帧输入，将按键交给战斗内核，再记录实际输入并更新录像游标。方向输入与实际触控位移分开记录。

修改战斗时以 [stepBattle](../src/simulation/BattleStep.cpp) 的实际调用次序为准。自机、关卡、敌人和弹幕依次更新，随后处理命中、碰撞、道具、特效和计时，再推进场景。对象池会复用本帧释放的空槽，改变查找方向或延迟释放都可能改变后续生成顺序。

模拟层在 `advanceScene` 调用 `present()` 后推进 Boss 眨眼和使魔动画。这些动画会消耗战斗随机数，快进和跳关时可以跳过绘制，仍需按原顺序更新动画。高刷新率插值使用独立的[运动记录](../src/presentation/render/MotionTracker.hpp)。

## 添加或修改攻击

以六面末符为例，准备阶段与正式攻击在 [AttackPhase.hpp](../src/simulation/stages/AttackPhase.hpp) 中有独立标识。[Stage6Boss.cpp](../src/simulation/stages/stage6/Stage6Boss.cpp) 分派阶段，[MarineBenefit.cpp](../src/simulation/stages/stage6/MarineBenefit.cpp) 管理入泡、分波召唤、轨道和击破反击。EX 末符涉及对话生成、多个首领与弹幕联动，可参阅 [SpaceTime.cpp](../src/simulation/stages/extra/SpaceTime.cpp)。

1. 在关卡目录定义阶段和行为，沿用对象池分配与固定步长更新。涉及槽位复用时，将共享参数的含义封装在该攻击的类型或访问函数中。
2. 需要新符卡时，核对[编号与难度映射](../src/simulation/boss/SpellCard.hpp)、[显示名称](../src/presentation/hud/SpellTitles.hpp)和[练习选单](../src/game/training/Training.cpp)。需要进泡的入口指向准备阶段。
3. 变更起点状态或路线后，按[练习目录的构建步骤](build.md#练习目录)重新生成并核验数据。改变字段时同步检查录像和练习两种序列化路径。

## 数学与录像

精确运算见 [simulation/math/](../src/simulation/math/)，编译选项见 [CMakeLists.txt](../CMakeLists.txt)。保留各处实际使用的 24、53、64 位精度、舍入时机、符号转换、运算次序和随机表游标。等价的实数公式可能产生不同的浮点结果，尤其要注意乘加融合、负零、非有限值和三角函数的边界。

原版八向 `.rpy` 由逐帧输入和 62 字节尾部组成。[录像编解码器](../src/game/replay/Replay.cpp)直接读取原文件。开局时按补丁版的规则初始化随机数。跳关时，游戏从已记录的最近起点静音推进到目标关卡，沿途把各关起点保存在内存中。

新录像使用版本化的 `THKKDREP` 格式。起点由[字段清单](../src/game/replay/StateFields.hpp)逐项编码，包含战斗状态和随机游标，另外保存平台随机种子、音乐和视频位置。编解码器处理校验与压缩，[ReplayStore](../src/storage/ReplayStore.cpp) 负责物理文件和保存前的回读。对象地址、编译器结构体布局和平台句柄不参与协议。

分关播放和重试共用 [GameSession::restore_start](../src/game/session/Session.cpp)。[恢复起点](../src/game/replay/Checkpoint.cpp)时先清除结局演出状态，再恢复战斗状态和随机游标。这样从片尾重新播放时，通关淡出不会遮住新画面。

练习目录由[离线工具](../tools/training/Generate.cpp)按路线生成。[Archive.cpp](../src/game/training/Archive.cpp) 按索引读取选定的起点。[Training.cpp](../src/game/training/Training.cpp) 应用菜单中的自机参数，再保存重试起点。进入练习时无需从关卡开头推进到目标符卡。

## 验证边界

[Web 验证构建](build.md#web)通过 [tools/verification/](../tools/verification/) 将游戏状态转换为与原程序采样相同的格式。正式构建不导出采样接口。[练习目录工具](build.md#练习目录)使用[无窗口后端](../tools/support/Headless.hpp)，可直接核对仓库内的练习入口。

固定基准共 60 项，包含 17 份原版录像、42 组 Omniverse 和 1 组 Extra 返回流程。另有 19 份原版录像用于检查能否正常播放至结束。数学基准逐位比较 311,500 组结果。通关录像的逐帧对照结果见[还原与验证](../README.md#还原与验证)。

原程序、个人存档、录像与实采基准留在本地。修改规则、随机数或精确数学后，先定位第一处分歧帧，依次核对输入、随机游标、槽位分配、舍入和写入次序。
