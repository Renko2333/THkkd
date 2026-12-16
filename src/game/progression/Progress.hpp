#pragma once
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
    static constexpr unsigned loadouts = 9;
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
    static constexpr unsigned routeIndex(unsigned difficulty, unsigned pilot, unsigned weapon) {
        return difficulty * loadouts + pilot * 3 + weapon;
    }
    const RouteRecord& route(unsigned difficulty, unsigned pilot, unsigned weapon) const {
        return routes[routeIndex(difficulty, pilot, weapon)];
    }
    RouteRecord& route(unsigned difficulty, unsigned pilot, unsigned weapon) {
        return routes[routeIndex(difficulty, pilot, weapon)];
    }
    std::uint32_t score(unsigned difficulty, unsigned loadout, unsigned spell) const {
        return difficulty == 5 ? challengeScores[loadout][spell - firstChallenge]
                               : routes[difficulty * loadouts + loadout].score;
    }
    void finishStage(unsigned difficulty, unsigned pilot, unsigned weapon, unsigned stage, unsigned score,
                     bool continued) {
        auto& record = route(difficulty, pilot, weapon);
        if (record.progress[stage] != 2) record.progress[stage] = continued ? 1 : 2;
        record.score = score;
    }
    void finishSpell(unsigned loadout, unsigned number, bool captured, bool timeout, bool playback) {
        if (playback && (!timeout || number >= firstChallenge)) return;
        auto& record = spellHistory[loadout][number - 1];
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
                        if ((weapon < 0 || w == weapon) && route(i, p, w).progress[5] == 2) return true;
        return false;
    }
};
}
