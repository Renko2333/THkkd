#include "resources/archive/Import.hpp"
#include <emscripten.h>

namespace {
EM_JS(void, progress, (int done, int total), {
    Module.progress(done, total);
});

EM_JS(void, emit_archive, (unsigned index, const unsigned char* data, unsigned count), {
    Module.archive(index, HEAPU8.subarray(data, data + count));
});

EM_JS(void, emit_image, (const char* key, int width, int height, int alpha, const unsigned char* data), {
    const pixels = HEAPU8.slice(data, data + width * height * 4);
    postMessage({ image: UTF8ToString(key), width, height, alpha: !!alpha, pixels }, [pixels.buffer]);
});

EM_JS(void, emit_sound, (const char* key, int music, const unsigned char* data, unsigned size), {
    const bytes = HEAPU8.subarray(data, data + size);
    if (music) {
        postMessage({ music: UTF8ToString(key), blob: new Blob([bytes], {type: 'audio/mpeg'}) });
    } else {
        const buffer = bytes.slice().buffer;
        postMessage({ sound: UTF8ToString(key), buffer }, [buffer]);
    }
});

EM_JS(void, emit_movie, (const char* key, unsigned index, unsigned offset, unsigned size), {
    postMessage({ movie: UTF8ToString(key), index, offset, size });
});

std::string error;
bool never_cancel() { return false; }

std::string decode(thkkd::AssetStore& store, bool images_only) {
    using namespace thkkd;
    int done = 0;
    std::string error;
    const auto total = static_cast<int>(store.entries().size());
    for (const auto& pair : store.entries()) {
        const auto& entry = pair.second;
        auto* name = entry.path.c_str();
        if (entry.kind == AssetKind::Image) {
            ImageData image;
            if (!store.image(entry, image, error)) return error + " " + name;
            emit_image(name, image.width, image.height, image.intrinsic_alpha, image.pixels.get());
        } else if (!images_only) {
            if (entry.kind == AssetKind::Movie) {
                emit_movie(name, static_cast<unsigned>(entry.archive), entry.data.offset, entry.data.size);
            } else if (entry.kind == AssetKind::Effect || entry.kind == AssetKind::Music) {
                std::vector<std::uint8_t> bytes;
                if (!store.read(entry, bytes, error)) return error + " " + name;
                emit_sound(name, entry.kind == AssetKind::Music, bytes.data(), bytes.size());
            }
        }
        progress(++done, total);
    }
    return {};
}
}

extern "C" {
EMSCRIPTEN_KEEPALIVE const char* extract_packages() {
    error = thkkd::import_archives({"/in/game.zip"}, [](unsigned index, const std::uint8_t* data, std::size_t count) {
        emit_archive(index, data, count);
        return true;
    }, progress, never_cancel);
    return error.empty() ? nullptr : error.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* read_packages(int verify, int images_only) {
    thkkd::AssetStore store;
    if (!store.mount("/in", error)) return error.c_str();
    error = verify ? thkkd::validate_archives(store, progress, never_cancel) : decode(store, images_only);
    return error.empty() ? nullptr : error.c_str();
}
}
