#include "resources/video/WmvDecoder.hpp"
#include <emscripten.h>
#include <memory>
#include <vector>

namespace {
struct Movie {
    thkkd::WmvDecoder decoder;
    std::vector<std::uint8_t> rgba;
};
}

extern "C" {
EMSCRIPTEN_KEEPALIVE Movie* video_open(const char* path, unsigned offset, unsigned size) {
    auto movie = std::make_unique<Movie>();
    if (!movie->decoder.open({path, offset, size})) return nullptr;
    movie->rgba.resize(movie->decoder.frame_size());
    return movie.release();
}
EMSCRIPTEN_KEEPALIVE void video_close(Movie* movie) { delete movie; }
EMSCRIPTEN_KEEPALIVE int video_width(Movie* movie) { return movie->decoder.width(); }
EMSCRIPTEN_KEEPALIVE int video_height(Movie* movie) { return movie->decoder.height(); }
EMSCRIPTEN_KEEPALIVE bool video_seek(Movie* movie, unsigned ms, bool loop) { return movie->decoder.seek(ms, loop); }
EMSCRIPTEN_KEEPALIVE double video_next(Movie* movie) { return movie->decoder.next(); }
EMSCRIPTEN_KEEPALIVE const std::uint8_t* video_pixels(Movie* movie) {
    movie->decoder.render(movie->rgba.data());
    return movie->rgba.data();
}
}
