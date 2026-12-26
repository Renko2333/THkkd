# 東方海恵堂　～ Marine Benefit.

**简体中文** · [English](README.en.md)

《东方海惠堂》日文原版的反编译项目。

游戏主体已用 C++ 还原，重新构建的 `th_kaikeidou.exe` 与日文原版逐字节一致。

跨平台支持、录像回放和练习器等功能见增强版 [thkkd-plus](https://github.com/Renko2333/thkkd-plus)。

## 完成度

| 项目 | 结果 |
|---|---:|
| 游戏函数还原 | ![](docs/progress.svg) **100%** |
| 可执行文件匹配 | ![](docs/progress.svg) **100%** |
| 已还原的游戏函数 | 639 / 639 |
| 匹配的指令字节 | 855,843 / 855,843 |
| 游戏主体剩余汇编代码 | 0 字节 |
| 匹配的文件字节 | 3,208,192 / 3,208,192 |
| 差异字节 | 0 |
| 可复现构建 | 已验证 |

指令字节统计包括 639 个游戏函数和 3 个由 VC++ 生成的数学辅助函数。

## 目标程序

日文原版 `th_kaikeidou.exe`（Windows x86）

**SHA-256**

```text
14547c3d93c24b90563c241dc257b3b17021fd6e3d8f48e4ab009a7b9154fd61
```

## 构建依赖

已在 Windows 11 x64 上使用 [Python 3.14（64 位）](https://www.python.org/downloads/windows/) 和系统自带的 `tar.exe` 验证构建。

首次构建时，脚本会从微软和 DX Library 官网下载约 799 MB 的文件，校验 SHA-256 后自动准备以下依赖。

- Microsoft Visual C++ 2008 Express SP1（x86）
- Windows SDK 6.0A
- Visual C++ 9.0 静态运行库
- DX Library 3.09

无需安装 Visual Studio，也无需原版游戏。再次构建时可直接使用本地缓存。

## 构建与验证

在仓库根目录打开 PowerShell，执行以下命令。

```powershell
python -B proj/build.py first
```

`first` 是本次构建的名称，对应输出目录 `build/first/`。再次构建时，换一个未使用的名称即可。

**`native/` — 原生构建**

脚本先用 Visual C++ 2008 编译、链接游戏，在 `build/first/native/` 下生成 `game.exe` 和配套的调试符号文件 `game.pdb`。这份 EXE 保留了本次构建的时间戳和 PDB 的唯一标识（GUID），可用于调试。

**`Release/` — 最终程序**

脚本再复制一份 `game.exe`，在副本中恢复原版的构建时间戳和 PDB GUID，并重新计算 PE 校验和。这个过程不改变游戏代码。

最终生成的 `build/first/Release/th_kaikeidou.exe` 与日文原版逐字节一致。脚本会自动核对文件大小和 SHA-256。

如有日文原版，可将示例中的原版程序路径替换为实际路径，直接逐字节比较。

```powershell
fc.exe /B "original\th_kaikeidou.exe" "build\first\Release\th_kaikeidou.exe"
```

修改源码后，可使用 `python -B proj/build.py local --native-only` 只生成原生版本，输出位于 `build/local/native/`。

运行游戏时需自行提供同版本的 `dat.dxa` 和 `bgm.dxa`。

## 许可

本项目为非官方反编译项目。MIT 许可证仅适用于本项目的自有源码及构建脚本。

《东方海惠堂》由原色空間制作，是东方 Project 的二次创作。原版程序、游戏数据、图像、音乐、音效及文本等内容的著作权归各自的权利人所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。
