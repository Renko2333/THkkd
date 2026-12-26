#pragma once

struct SaveData {
    int matchless, musicVolume, effectVolume, showBackground, optionValue;
    int highScore[5][3][3];
    int secondaryScore[3][3][40];
    int stageProgress[5][3][3][7];
    int spellRecord[3][3][160][2];
    int secondarySpellRecord[3][3][40][2];
};
extern SaveData saveData, editData;
