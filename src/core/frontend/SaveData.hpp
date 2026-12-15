// 依据 0x005e50e0、0x005e5930、0x005e5ae0 恢复的存档布局与调用顺序。
#pragma once
#include "game/input/Bindings.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace kaikeidou {
struct SpellRecord {
    std::uint32_t attempts = 0, captures = 0;
};
struct SaveData {
    std::array<std::uint32_t, 9> bindings{};
    std::array<std::uint32_t, 5> options{};
    std::array<std::uint32_t, 5 * 3 * 3 * 7> progress{};
    std::array<std::uint32_t, 5 * 3 * 3> scores{};
    std::array<std::uint32_t, 3 * 3 * 40> extra_scores{};
    std::array<SpellRecord, 3 * 3 * 160> spells{};
    std::array<SpellRecord, 3 * 3 * 40> extra_spells{};
    static constexpr std::size_t byte_count = 17336;
};

inline constexpr unsigned omniRecordIndex(unsigned loadout, unsigned spell) {
    return loadout * 40 + spell - 153;
}
template <class Data> inline auto& spellRecord(Data& data, unsigned loadout, unsigned spell, bool omniverse) {
    return omniverse ? data.extra_spells[omniRecordIndex(loadout, spell)] : data.spells[loadout * 160 + spell];
}

inline constexpr std::array<std::string_view, 5> save_names{{"th_kaikeidou01.dat", "th_kaikeidou_score00.dat",
                                                             "th_kaikeidou_score10.dat", "th_kaikeidou_spell01.dat",
                                                             "th_kaikeidou_spell10.dat"}};

// 平台层负责文件句柄及音量应用；核心保持逐个四字节元素读写的原顺序。
struct SaveIO {
    virtual ~SaveIO() = default;
    virtual bool open(std::string_view name, bool writing) = 0;
    virtual std::size_t read(std::uint8_t* destination, std::size_t count) = 0;
    virtual void write(const std::uint8_t* source, std::size_t count) = 0;
    virtual void close() = 0;
};
namespace savedata_detail {
template <class T, std::size_t N> void read_words(SaveIO& io, std::array<T, N>& words) {
    const auto read = [&](std::uint32_t& word) {
        std::array<std::uint8_t, 4> bytes{};
        const auto count = io.read(bytes.data(), bytes.size());
        // 原程序忽略 fread 的返回值，短读覆盖收到的字节并保留其余旧值。
        for (std::size_t i = 0; i < count && i < 4; ++i) {
            const auto shift = static_cast<unsigned>(i * 8);
            word = (word & ~(0xffu << shift)) | (std::uint32_t(bytes[i]) << shift);
        }
    };
    for (auto& entry : words) {
        if constexpr (std::is_same_v<T, SpellRecord>) {
            read(entry.attempts);
            read(entry.captures);
        } else
            read(entry);
    }
}
template <class T, std::size_t N> void write_words(SaveIO& io, const std::array<T, N>& words) {
    const auto write = [&](std::uint32_t word) {
        std::array<std::uint8_t, 4> bytes{};
        for (unsigned i = 0; i < 4; ++i)
            bytes[i] = static_cast<std::uint8_t>(word >> (i * 8));
        io.write(bytes.data(), bytes.size());
    };
    for (const auto& entry : words) {
        if constexpr (std::is_same_v<T, SpellRecord>) {
            write(entry.attempts);
            write(entry.captures);
        } else
            write(entry);
    }
}
template <class T, std::size_t N>
void load_array(SaveIO& io, std::string_view name, std::array<T, N>& words, T default_value = {}) {
    if (io.open(name, false)) {
        read_words(io, words);
        io.close();
    } else
        words.fill(default_value);
}
template <class T, std::size_t N>
void store_array(SaveIO& io, std::string_view name, const std::array<T, N>& words) {
    if (io.open(name, true)) {
        write_words(io, words);
        io.close();
    }
}
}

inline void load_savedata(SaveData& state, SaveIO& io) {
    using namespace savedata_detail;
    if (io.open(save_names[0], false)) {
        read_words(io, state.bindings);
        read_words(io, state.options);
        read_words(io, state.progress);
        io.close();
    } else {
        state.bindings = logicalBindings;
        state.options = {{0, 100, 80, 1, 0}};
        state.progress.fill(0);
    }
    load_array(io, save_names[1], state.scores, 10000000u);
    load_array(io, save_names[2], state.extra_scores, 10000u);
    load_array(io, save_names[3], state.spells);
    load_array(io, save_names[4], state.extra_spells);
}

inline void store_spell_records(const SaveData& state, SaveIO& io) {
    savedata_detail::store_array(io, save_names[3], state.spells);
    savedata_detail::store_array(io, save_names[4], state.extra_spells);
}
inline void store_scores_and_settings(const SaveData& state, SaveIO& io) {
    using namespace savedata_detail;
    if (io.open(save_names[0], true)) {
        write_words(io, state.bindings);
        write_words(io, state.options);
        write_words(io, state.progress);
        io.close();
    }
    store_array(io, save_names[1], state.scores);
}
}
