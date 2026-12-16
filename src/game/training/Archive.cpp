#include "game/training/Archive.hpp"
#include "game/replay/StateFields.hpp"
#include "miniz.h"
#include <cstring>

namespace kaikeidou::training {
bool Archive::open(std::vector<std::uint8_t> data) {
    if (data.size() < headerBytes || std::memcmp(data.data(), signature, 8) || read_u32(data.data() + 8) != version)
        return false;
    const auto count = read_u32(data.data() + 12);
    if (!count || count > (data.size() - headerBytes) / entryBytes ||
        read_u32(data.data() + 16) != checkpoint::detail::length<true>())
        return false;
    const auto* entries = data.data() + headerBytes;
    const auto crc = mz_crc32(0, entries, count * entryBytes);
    if (crc != read_u32(data.data() + 20)) return false;
    std::size_t offset = headerBytes + count * entryBytes;
    for (unsigned i = 0; i < count; ++i) {
        const auto* row = entries + i * entryBytes;
        const auto n = read_u32(row + 8);
        if ((i && read_u32(row - entryBytes) >= read_u32(row)) || read_u32(row + 4) != offset ||
            n > data.size() - offset || read_u32(row + 12) > 16)
            return false;
        offset += n;
    }
    if (offset != data.size()) return false;
    bytes_ = std::move(data);
    return true;
}

bool Archive::restore(const RunSpec& spec, GameState& world, MediaPosition& media, std::uint32_t& seed,
                      std::uint32_t& track) const {
    const auto id = key(spec);
    const auto* entries = bytes_.data() + headerBytes;
    unsigned first = 0;
    const auto count = read_u32(bytes_.data() + 12);
    unsigned last = count;
    while (first < last) {
        const unsigned mid = first + (last - first) / 2;
        if (read_u32(entries + mid * entryBytes) < id)
            first = mid + 1;
        else
            last = mid;
    }
    if (first == count) return false;
    const auto* entry = entries + first * entryBytes;
    if (read_u32(entry) != id) return false;
    const auto offset = read_u32(entry + 4), size = read_u32(entry + 8);
    using namespace checkpoint::detail;
    std::vector<std::uint8_t> raw(length<true>());
    mz_ulong n = raw.size();
    if (!size || mz_uncompress(raw.data(), &n, bytes_.data() + offset, size) != MZ_OK || n != raw.size())
        return false;
    Fields<Reader> reader{{raw.data()}};
    std::uint32_t cursor = 0;
    fields<true>(reader, world, cursor);
    if (cursor >= random_table.size()) return false;
    world.random = Random(cursor);
    seed = read_u32(entry + 16);
    track = read_u32(entry + 12);
    media.music = 0;
    for (unsigned j = 0; j < media.movies.size(); ++j)
        media.movies[j] = MoviePosition::decode(read_u32(entry + 20 + 4 * j));
    return true;
}
}
