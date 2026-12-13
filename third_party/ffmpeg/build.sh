#!/bin/sh
set -eu

case "$1" in
    wasm32)
        set -- --disable-pthreads --disable-w32threads --disable-os2threads --enable-small \
            --enable-cross-compile --target-os=none --arch=wasm32 --cc=emcc --cxx=em++ \
            --ar=emar --nm=emnm --ranlib=emranlib --strip=llvm-strip --disable-inline-asm \
            --extra-cflags='-Oz -ffunction-sections -fdata-sections' --disable-iconv --prefix=./wasm32
        ;;
    android)
        set -- --prefix=./android-arm64 --target-os=android --arch=aarch64 --enable-cross-compile \
            --enable-pic --cc=aarch64-linux-android24-clang --cxx=aarch64-linux-android24-clang++ \
            --ar=llvm-ar --ranlib=llvm-ranlib --nm=llvm-nm --strip=llvm-strip --extra-cflags='-O3 -fPIC'
        ;;
    *) exit 2 ;;
esac

./configure --disable-asm --disable-stripping --disable-programs --disable-doc --disable-debug \
    --disable-runtime-cpudetect --disable-autodetect --disable-avdevice --disable-postproc \
    --disable-swresample --disable-avfilter --disable-network --disable-everything \
    --enable-demuxer=asf --enable-decoder=wmv3 --enable-parser=vc1 --enable-protocol=file \
    --enable-swscale "$@"
make -j"${JOBS:-4}" install-libs install-headers
