#include "runtime/resources/DxaArchive.hpp"
#include <emscripten.h>

EM_JS(void, progress, (int done, int total), {
    Module.progress(done, total);
});

EM_JS(void, emit_file, (const char* name, const unsigned char* bytes, unsigned size,
                        const unsigned char* header, unsigned header_size), {
    const data = HEAPU8.subarray(bytes, bytes + size);
    Module.emitFile(UTF8ToString(name), data, header ? HEAPU8.subarray(header, header + header_size) : null);
});

extern "C" EMSCRIPTEN_KEEPALIVE const char* import_assets(int zip) {
    static std::string error;
    thkkd::AssetStore store("");
    store.on_entry = [](const thkkd::AssetEntry& entry, const thkkd::AssetBytes& data) {
        emit_file(entry.rel_path.c_str(), data.bytes, data.size, data.header, data.header_size);
    };
    const std::vector<std::string> files = zip
        ? std::vector<std::string>{"/in/game.zip"}
        : std::vector<std::string>{"/in/dat.dxa", "/in/bgm.dxa"};
    return store.import_from_paths(files, error, progress) ? nullptr : error.c_str();
}
