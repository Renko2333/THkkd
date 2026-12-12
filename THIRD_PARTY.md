# 第三方组件与许可说明

| 组件 | 适用端 | 许可证 | 位置 |
| --- | --- | --- | --- |
| 软件 x87 内核（Bochs / SoftFloat 子集） | 共享 | BSD / LGPL-2.1 | [`third_party/x87/`](third_party/x87) |
| GNU Unifont 15.1.05 | Web、Android | SIL OFL 1.1 | [`third_party/unifont/`](third_party/unifont) |
| GARbro（DXA 结构参考） | Web、Android | MIT | [`third_party/GARbro-LICENSE.txt`](third_party/GARbro-LICENSE.txt) |
| SDL3 3.4.22 | Android | zlib | [`third_party/SDL3-LICENSE.txt`](third_party/SDL3-LICENSE.txt) |
| FFmpeg 5.1.4（WMV3/ASF 解码） | Android | LGPL-2.1 | [`third_party/ffmpeg/android/`](third_party/ffmpeg/android) |
| miniaudio / miniz / stb | Web、Android | MIT / Public Domain | [`third_party/single_headers/`](third_party/single_headers) |
| Emscripten | Web（外部工具链） | MIT / NCSA | 由用户本地提供 |

## 媒体依赖

Web 导入器使用 [@ffmpeg/core 0.12.10](https://www.npmjs.com/package/@ffmpeg/core/v/0.12.10) 在 Worker 中转换背景视频。[npm 锁文件](platforms/web/package-lock.json) 固定来源与完整性校验值。Web 成品包含该包的 ES 模块和 WebAssembly 文件，许可为 [GPL-2.0-or-later](third_party/FFmpeg-GPL-2.txt)。

Android 采用 [FFmpeg 5.1.4](https://ffmpeg.org/releases/ffmpeg-5.1.4.tar.xz) 的 arm64 静态库，包含 ASF 解封装、WMV3 视频解码和像素格式转换。许可全文见 [LGPL 2.1](third_party/FFmpeg-LGPL-2.1.txt)。仓库保留 arm64 构建实际使用的头文件及四个静态库。源码归档 SHA-256 为 `54383bb890a1cd62580e9f1eaa8081203196ed53bde9e98fb6b0004423f49063`。

Gradle 从 [SDL 官方发布页](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.22) 获取源码 ZIP。[Android 构建配置](platforms/android/app/build.gradle) 固定版本和 SHA-256，支持[离线构建](docs/build.md#离线构建)。

## Android 媒体库重建

将 Android NDK 的 LLVM 工具目录加入 PATH，在 FFmpeg 5.1.4 源码根目录使用相对路径构建，避免将开发机目录写入库。把生成的 `android-arm64` 内的头文件和静态库替换到 [arm64-v8a](third_party/ffmpeg/android/arm64-v8a)，再重新运行 Gradle 链接 APK。

```sh
./configure --prefix=./android-arm64 --target-os=android --arch=aarch64 \
  --enable-cross-compile --disable-asm --disable-stripping --disable-programs \
  --disable-doc --disable-debug --disable-runtime-cpudetect --disable-autodetect \
  --enable-pic --cc=aarch64-linux-android24-clang --cxx=aarch64-linux-android24-clang++ \
  --ar=llvm-ar --ranlib=llvm-ranlib --nm=llvm-nm --strip=llvm-strip \
  --extra-cflags='-O3 -fPIC' --disable-avdevice --disable-postproc --disable-swresample \
  --disable-avfilter --disable-network --disable-everything --enable-demuxer=asf \
  --enable-decoder=wmv3 --enable-parser=vc1 --enable-protocol=file --enable-swscale
make -j4
make install-libs install-headers
```
