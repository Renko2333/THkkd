# 第三方组件与许可说明

| 组件 | 适用端 | 许可证 | 位置 |
| --- | --- | --- | --- |
| 软件 x87 内核（Bochs / SoftFloat 子集） | 共享 | BSD / LGPL-2.1 | [`third_party/x87/`](third_party/x87) |
| GNU Unifont 15.1.05 | Web、Android | SIL OFL 1.1 | [`third_party/unifont/`](third_party/unifont) |
| GARbro（DXA 结构参考） | Web、Android | MIT | [`third_party/GARbro-LICENSE.txt`](third_party/GARbro-LICENSE.txt) |
| SDL3 3.4.22 | Android | zlib | [`third_party/SDL3-LICENSE.txt`](third_party/SDL3-LICENSE.txt) |
| FFmpeg 5.1.4（WMV3/ASF 解码） | Web、Android | LGPL-2.1 | [`third_party/ffmpeg/`](third_party/ffmpeg) |
| miniaudio / miniz / stb | Web、Android | MIT / Public Domain | [`third_party/single_headers/`](third_party/single_headers) |
| Emscripten | Web（外部工具链） | MIT / NCSA | 由用户本地提供 |

## 媒体依赖

背景视频使用 [FFmpeg 5.1.4](https://ffmpeg.org/releases/ffmpeg-5.1.4.tar.xz) 解封装、解码和转换像素格式。Web 与 Android 使用同一份[播放器核心](src/runtime/media/WmvDecoder.cpp)。仓库保留所需的公共头文件，以及两个目标平台的 `avformat`、`avcodec`、`swscale` 和 `avutil` 静态库。许可全文见 [LGPL 2.1](third_party/FFmpeg-LGPL-2.1.txt)。

Gradle 从 [SDL 官方发布页](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.22) 获取源码 ZIP。[Android 构建配置](platforms/android/app/build.gradle) 固定版本和 SHA-256，支持[离线构建](docs/build.md#离线构建)。

## 重建媒体库

下载上述源码归档并核对 SHA-256 `54383bb890a1cd62580e9f1eaa8081203196ed53bde9e98fb6b0004423f49063`。每个目标用一份干净的解压目录，在其根目录运行[构建脚本](third_party/ffmpeg/build.sh)。将 `THKKD` 设为本仓库的绝对路径。

| 目标 | 工具链与命令 | 生成目录 | 仓库内对应目录 |
| --- | --- | --- | --- |
| Web | 激活 Emscripten，执行 `sh "$THKKD/third_party/ffmpeg/build.sh" wasm32` | `wasm32/lib` | `third_party/ffmpeg/wasm32/lib` |
| Android | 将 NDK 的 LLVM 工具目录加入 PATH，执行 `sh "$THKKD/third_party/ffmpeg/build.sh" android` | `android-arm64/lib` | `third_party/ffmpeg/android/arm64-v8a/lib` |

把四个静态库复制到对应目录，再按[构建说明](docs/build.md)重新链接。工具链版本也见该文档。
