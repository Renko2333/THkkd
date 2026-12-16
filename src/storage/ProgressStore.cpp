#include "storage/AtomicWrite.hpp"
#include "storage/ProgressStore.hpp"
#include "storage/Binary.hpp"
#include "miniz.h"
#include <algorithm>
#include <array>
#include <fstream>
#include <string_view>
#ifndef __EMSCRIPTEN__
#include <mutex>
#include <thread>
#include <condition_variable>
#endif

namespace kaikeidou {
namespace fs = std::filesystem;
namespace {
constexpr std::string_view signature = "THKKDSAV";
constexpr unsigned version = 1;
constexpr unsigned header = 16;
constexpr unsigned words =
    4 + 5 * Progress::loadouts * 8 + Progress::loadouts * (Progress::spellsPerLoadout * 2 + Progress::challenges);
using Encoded = std::array<std::uint8_t, header + 4 * words>;

template <class Data, class IO> void fields(Data& data, IO io) {
    io(data.options.musicVolume);
    io(data.options.effectVolume);
    io(data.options.backgrounds);
    io(data.options.matchless);
    for (auto& route : data.routes) {
        io(route.score);
        for (auto& state : route.progress)
            io(state);
    }
    for (auto& pilot : data.spellHistory)
        for (auto& spell : pilot) {
            io(spell.attempts);
            io(spell.captures);
        }
    for (auto& pilot : data.challengeScores)
        for (auto& score : pilot)
            io(score);
}

std::uint32_t checksum(const Encoded& bytes) {
    return static_cast<std::uint32_t>(mz_crc32(0, bytes.data() + header, bytes.size() - header));
}

bool writeProgress(const fs::path& file, const Progress& data) {
    Encoded bytes;
    std::copy(signature.begin(), signature.end(), bytes.begin());
    put_u32(bytes.data() + 8, version);
    auto cursor = bytes.data() + header;
    fields(data, [&](std::uint32_t value) {
        put_u32(cursor, value);
        cursor += 4;
    });
    put_u32(bytes.data() + 12, checksum(bytes));
    return storage::replaceFile(file, [&](std::ostream& out) {
               out.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
           }) == storage::WriteResult::Saved;
}
}

bool ensureProgressFile(const fs::path& root) {
    const auto file = root / progressName;
    std::error_code ec;
    if (fs::exists(file, ec)) return true;
    return !ec && writeProgress(file, Progress{});
}

bool readProgress(const fs::path& path, Progress& data) {
    Encoded bytes;
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input || input.tellg() != std::streamoff(bytes.size())) return false;
    input.seekg(0);
    if (!input.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) return false;
    if (!std::equal(signature.begin(), signature.end(), bytes.begin()) || read_u32(bytes.data() + 8) != version ||
        read_u32(bytes.data() + 12) != checksum(bytes))
        return false;
    const auto* cursor = bytes.data() + header;
    if (read_u32(cursor) > 100 || read_u32(cursor + 4) > 100 || read_u32(cursor + 8) > 1 ||
        read_u32(cursor + 12) > 1)
        return false;
    Progress loaded;
    fields(loaded, [&](auto& value) {
        value = read_u32(cursor);
        cursor += 4;
    });
    for (const auto& record : loaded.routes)
        for (auto value : record.progress)
            if (value > 2) return false;
    data = loaded;
    return true;
}

#ifdef __EMSCRIPTEN__
struct ProgressStore::Writer {
    fs::path file;
    bool saved = true;
    explicit Writer(const fs::path& path) : file(path) {}
    void submit(const Progress& data) { saved = writeProgress(file, data); }
    bool wait() const { return saved; }
};
#else
struct ProgressStore::Writer {
    fs::path file;
    std::mutex mutex;
    std::condition_variable changed;
    Progress pending;
    bool dirty = false, busy = false, stop = false, saved = true;
    std::thread worker;

    explicit Writer(const fs::path& path) : file(path), worker([this] { run(); }) {}
    ~Writer() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stop = true;
        }
        changed.notify_one();
        worker.join();
    }
    void submit(const Progress& data) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            pending = data;
            dirty = true;
        }
        changed.notify_one();
    }
    bool wait() {
        std::unique_lock<std::mutex> lock(mutex);
        changed.wait(lock, [&] { return !dirty && !busy; });
        return saved;
    }
    void run() {
        std::unique_lock<std::mutex> lock(mutex);
        for (;;) {
            changed.wait(lock, [&] { return dirty || stop; });
            if (!dirty) return;
            const auto data = pending;
            dirty = false;
            busy = true;
            lock.unlock();
            const auto success = writeProgress(file, data);
            lock.lock();
            saved = success;
            busy = false;
            changed.notify_all();
        }
    }
};
#endif

ProgressStore::ProgressStore(const std::string& root) : file(fs::u8path(root) / progressName) {
}
ProgressStore::~ProgressStore() = default;

bool ProgressStore::load(Progress& data) {
    std::error_code ec;
    const bool hasFile = fs::exists(file, ec);
    if (ec || (hasFile && !readProgress(file, data))) return false;
    writer = std::make_unique<Writer>(file);
    return true;
}
void ProgressStore::save(const Progress& data) {
    if (writer) writer->submit(data);
}
bool ProgressStore::flush() {
    return writer && writer->wait();
}
}
