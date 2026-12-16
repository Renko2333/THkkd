#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/boss/SpellCard.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
struct GameOptions {
    std::uint32_t musicVolume = 100;
    std::uint32_t effectVolume = 80;
    bool backgrounds = true;
    bool matchless = false;
    bool operator!=(const GameOptions& rhs) const {
        return musicVolume != rhs.musicVolume || effectVolume != rhs.effectVolume ||
               backgrounds != rhs.backgrounds || matchless != rhs.matchless;
    }
};

struct SpellRecord {
    std::uint32_t attempts = 0, captures = 0;
};

struct RouteRecord {
    std::uint32_t score = 10000000;
    std::array<std::uint32_t, 7> progress{};
};

struct Progress {
    static constexpr unsigned loadouts = Loadout::count;
    static constexpr unsigned spellsPerLoadout = spells::MoreLight.number;
    static constexpr unsigned firstChallenge = spells::TanukiSlumber.number;
    static constexpr unsigned challenges = spellsPerLoadout - firstChallenge + 1;
    GameOptions options;
    std::array<RouteRecord, 5 * loadouts> routes{};
    std::array<std::array<SpellRecord, spellsPerLoadout>, loadouts> spellHistory{};
    std::array<std::array<std::uint32_t, challenges>, loadouts> challengeScores{};

    Progress() {
        for (auto& scores : challengeScores)
            scores.fill(10000);
    }
    static constexpr unsigned routeIndex(unsigned difficulty, Loadout loadout) {
        return difficulty * loadouts + loadout.index();
    }
    const RouteRecord& route(unsigned difficulty, Loadout loadout) const {
        return routes[routeIndex(difficulty, loadout)];
    }
    RouteRecord& route(unsigned difficulty, Loadout loadout) { return routes[routeIndex(difficulty, loadout)]; }
    std::uint32_t score(unsigned difficulty, Loadout loadout, unsigned spell) const {
        return difficulty == 5 ? challengeScores[loadout.index()][spell - firstChallenge]
                               : route(difficulty, loadout).score;
    }
    void finishStage(unsigned difficulty, Loadout loadout, unsigned stage, unsigned score, bool continued) {
        auto& record = route(difficulty, loadout);
        if (record.progress[stage] != 2) record.progress[stage] = continued ? 1 : 2;
        record.score = score;
    }
    void finishSpell(Loadout loadout, unsigned number, bool captured, bool timeout, bool playback) {
        if (playback && (!timeout || number >= firstChallenge)) return;
        auto& record = spellHistory[loadout.index()][number - 1];
        ++record.attempts;
        if (captured) ++record.captures;
    }
    bool omniverseUnlocked() const {
        for (unsigned i = 4 * loadouts; i < routes.size(); ++i)
            if (routes[i].progress[6] == 2) return true;
        return false;
    }
    bool extraUnlocked(int pilot = -1, int weapon = -1) const {
        for (int i = 0; i < 4; ++i)
            for (int p = 0; p < 3; ++p)
                if (pilot < 0 || p == pilot)
                    for (int w = 0; w < 3; ++w)
                        if ((weapon < 0 || w == weapon) && route(i, {unsigned(p), unsigned(w)}).progress[5] == 2)
                            return true;
        return false;
    }
};
}
