#include "runtime/resources/DxaArchive.hpp"
#include <emscripten.h>

EM_JS(void, progress, (int done, int total), {
    Module.progress(done, total);
});

EM_JS(void, emit_file, (const char* name, const char* path), {
    const file = UTF8ToString(path);
    Module.emitFile(UTF8ToString(name), FS.readFile(file));
    FS.unlink(file);
});

extern "C" EMSCRIPTEN_KEEPALIVE const char* import_assets(int zip) {
    static std::string error;
    thkkd::AssetStore store("/out");
    store.on_entry = [](const thkkd::AssetEntry& entry) {
        emit_file(entry.rel_path.c_str(), entry.disk_path.c_str());
    };
    const std::vector<std::string> files = zip
        ? std::vector<std::string>{"/in/game.zip"}
        : std::vector<std::string>{"/in/dat.dxa", "/in/bgm.dxa"};
    return store.import_from_paths(files, error, [](int done, int total, const char*) {
        progress(done, total);
    }) ? nullptr : error.c_str();
}
