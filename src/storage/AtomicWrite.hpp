#pragma once
#include <cerrno>
#include <filesystem>
#include <fstream>

namespace kaikeidou::storage {
enum class WriteResult { Saved, NoSpace, WriteFailed, Invalid, ReplaceFailed };

template <class Writer>
WriteResult replaceFile(const std::filesystem::path& destination, Writer write,
                        bool (*verify)(const std::filesystem::path&) = nullptr) {
    auto temporary = destination;
    temporary += ".writing";
    errno = 0;
    std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
    if (!out) return errno == ENOSPC ? WriteResult::NoSpace : WriteResult::WriteFailed;
    write(out);
    const int error = out ? 0 : errno;
    out.close();
    std::error_code ec;
    WriteResult result;
    if (!out)
        result = error == ENOSPC || errno == ENOSPC ? WriteResult::NoSpace : WriteResult::WriteFailed;
    else if (verify && !verify(temporary))
        result = WriteResult::Invalid;
    else {
        std::filesystem::rename(temporary, destination, ec);
        if (!ec) return WriteResult::Saved;
        result = WriteResult::ReplaceFailed;
    }
    std::filesystem::remove(temporary, ec);
    return result;
}
}
