#pragma once
#include "game/session/Run.hpp"
#include <string>
#include <array>
#include "simulation/boss/SpellCard.hpp"

namespace kaikeidou {
enum class Section : unsigned { Opening, Midboss, SecondHalf, Boss, FirstHalf };
unsigned adjacent_section(const RunSpec&, int direction);
const char* section_name(unsigned section);
bool valid_training(const RunSpec&);
bool load_training(const std::string& root, RunSpec&);
bool save_training(const std::string& root, const RunSpec&);

struct Attack {
    unsigned entry = 0;
    SpellCard spell;
    unsigned nonspell = 0;
};

class Attacks {
    std::array<Attack, 19> entries{};
    unsigned count = 1;
    unsigned nonspells = 0;

public:
    template <class Phase> void add(Phase phase, SpellCard spell = {}) {
        entries[count++] = {static_cast<unsigned>(phase), spell, spell.number ? 0 : ++nonspells};
    }
    auto begin() const { return entries.begin(); }
    auto end() const { return begin() + count; }
    unsigned size() const { return count; }
    const Attack& operator[](unsigned index) const { return entries[index]; }
    const Attack* find(unsigned phase) const;
};
Attacks training_attacks(const RunSpec&);
}
