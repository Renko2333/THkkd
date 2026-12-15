#pragma once
#include "runtime/replay/Replay.hpp"

namespace kaikeidou {
enum class Section : unsigned { Opening, Midboss, SecondHalf, Boss, FirstHalf };
unsigned adjacent_section(const RunSpec&, int direction);
const char* section_name(unsigned section);
bool valid_training(const RunSpec&);
bool load_training(const std::string& root, RunSpec&);
bool save_training(const std::string& root, const RunSpec&);

struct Attack {
    unsigned entry;
    std::string name;
    bool gbk;
};
std::vector<Attack> training_attacks(const RunSpec&);
}
