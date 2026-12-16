#include "game/session/GameHost.hpp"
#include "resources/Backgrounds.hpp"
#include "simulation/background/Initialize.hpp"
#include "simulation/Rules.hpp"

namespace kaikeidou {
void GameHost::resetScenery() {
    for (unsigned i = 0; i < movies_.size(); ++i)
        closeMovie(static_cast<MovieSlot>(i));
    world_.layers.fill(0);
}

void GameHost::bindLayer(unsigned index, Scenery image) {
    auto& handle = world_.assets.scenery[static_cast<unsigned>(image)];
    if (!handle) handle = backend_.loadGraph(sourcePath(image));
    world_.layers[index] = handle;
}

void GameHost::openMovie(MovieSlot slot, VideoClip clip) {
    world_.layers[movieLayer(slot)] = backend_.openMovie(slot, sourcePath(clip), clip == VideoClip::StageThree);
    movies_[unsigned(slot)].loaded = true;
}

void GameHost::closeMovie(MovieSlot slot) {
    auto& clock = movies_[static_cast<unsigned>(slot)];
    if (!clock.loaded) return;
    backend_.closeMovie(slot);
    world_.layers[movieLayer(slot)] = 0;
    clock = {};
}

void GameHost::playMovie(MovieSlot slot, bool restart) {
    auto& clock = movies_[static_cast<unsigned>(slot)];
    clock.play(world_.replay.cursor, restart);
    if (silent) return;
    if (restart) backend_.seekMovie(slot, 0);
    backend_.setMoviePlaying(slot, true);
}

void GameHost::pauseMovie(MovieSlot slot) {
    auto& clock = movies_[static_cast<unsigned>(slot)];
    if (!clock.loaded) return;
    clock.pause(world_.replay.cursor);
    if (!silent) backend_.setMoviePlaying(slot, false);
}

void GameHost::restoreScenery() {
    if (world_.stage.index != 1) return;
    if (world_.background.oceanLayer() >= OceanLayer::OceanA)
        closeMovie(MovieSlot::Approach);
    else if (!movies_[static_cast<unsigned>(MovieSlot::Approach)].loaded)
        openMovie(MovieSlot::Approach, VideoClip::Approach);
}

void GameHost::pauseBackground() {
    pauseScenery(*this, world_.stage.index);
}

void GameHost::suspendScenery(bool suspended) {
    if (silent) return;
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (movies_[i].playing) backend_.setMoviePlaying(static_cast<MovieSlot>(i), !suspended);
    }
}

void GameHost::controlMovies(bool restart) {
    resumeScenery(*this, world_.stage.index, world_.background.oceanLayer(), restart);
}

void GameHost::changeStage() {
    prepareScenery(*this, world_.stage, world_.background, world_.meshes, world_.player, world_.random,
                   battlePrecision);
    controlMovies(true);
}
}
