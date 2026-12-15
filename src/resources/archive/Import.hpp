#pragma once
#include "resources/archive/DxaArchive.hpp"
#include <functional>

namespace thkkd {
using ArchiveWriter = std::function<bool(unsigned, const std::uint8_t*, std::size_t)>;
using ImportProgress = std::function<void(int, int)>;
using CancelImport = std::function<bool()>;

std::string import_archives(const std::vector<std::string>& paths, const ArchiveWriter& write,
                            const ImportProgress& progress, const CancelImport& cancelled);
std::string validate_archives(AssetStore& store, const ImportProgress& progress, const CancelImport& cancelled);
}
