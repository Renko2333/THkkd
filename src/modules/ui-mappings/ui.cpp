#include <stdio.h>
#include "../special-menu/special.h"

void saveSettingsAndScores()
{
    FILE *fp;
    int i, j, k, l;
    fp = fopen("th_kaikeidou01.dat", "wb");
    if (fp != NULL) {
        fwrite(&configpad.left, sizeof(int), 1, fp);
        fwrite(&configpad.right, sizeof(int), 1, fp);
        fwrite(&configpad.up, sizeof(int), 1, fp);
        fwrite(&configpad.down, sizeof(int), 1, fp);
        fwrite(&configpad.shot, sizeof(int), 1, fp);
        fwrite(&configpad.bomb, sizeof(int), 1, fp);
        fwrite(&configpad.slow, sizeof(int), 1, fp);
        fwrite(&configpad.pause, sizeof(int), 1, fp);
        fwrite(&configpad.skip, sizeof(int), 1, fp);
        fwrite(&saveData.matchless, sizeof(int), 1, fp);
        fwrite(&saveData.musicVolume, sizeof(int), 1, fp);
        fwrite(&saveData.effectVolume, sizeof(int), 1, fp);
        fwrite(&saveData.showBackground, sizeof(int), 1, fp);
        fwrite(&saveData.optionValue, sizeof(int), 1, fp);
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    for (l = 0; l <= 6; l++) {
                        fwrite(&saveData.stageProgress[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_score00.dat", "wb");
    if (fp != NULL) {
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    fwrite(&saveData.highScore[i][j][k], sizeof(int), 1, fp);
                }
            }
        }
        fclose(fp);
    }
}

void saveSpellRecords()
{
    FILE *fp;
    int i, j, k, l;
    fp = fopen("th_kaikeidou_spell01.dat", "wb");
    if (fp != NULL) {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 159; k++) {
                    for (l = 0; l <= 1; l++) {
                        fwrite(&saveData.spellRecord[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_spell10.dat", "wb");
    if (fp != NULL) {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 39; k++) {
                    for (l = 0; l <= 1; l++) {
                        fwrite(&saveData.secondarySpellRecord[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
}

void loadSaveData()
{
    FILE *fp;
    int i, j, k, l;
    fp = fopen("th_kaikeidou01.dat", "rb");
    if (fp == NULL) {
        configpad.left = 1;
        configpad.right = 2;
        configpad.up = 3;
        configpad.down = 0;
        configpad.shot = 5;
        configpad.bomb = 4;
        configpad.slow = 11;
        configpad.pause = 13;
        configpad.skip = 6;
        saveData.matchless = 0;
        saveData.musicVolume = 100;
        saveData.effectVolume = 80;
        saveData.showBackground = 1;
        saveData.optionValue = 0;
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    for (l = 0; l <= 6; l++) {
                        saveData.stageProgress[i][j][k][l] = 0;
                    }
                }
            }
        }
    } else {
        fread(&configpad.left, sizeof(int), 1, fp);
        fread(&configpad.right, sizeof(int), 1, fp);
        fread(&configpad.up, sizeof(int), 1, fp);
        fread(&configpad.down, sizeof(int), 1, fp);
        fread(&configpad.shot, sizeof(int), 1, fp);
        fread(&configpad.bomb, sizeof(int), 1, fp);
        fread(&configpad.slow, sizeof(int), 1, fp);
        fread(&configpad.pause, sizeof(int), 1, fp);
        fread(&configpad.skip, sizeof(int), 1, fp);
        fread(&saveData.matchless, sizeof(int), 1, fp);
        fread(&saveData.musicVolume, sizeof(int), 1, fp);
        fread(&saveData.effectVolume, sizeof(int), 1, fp);
        fread(&saveData.showBackground, sizeof(int), 1, fp);
        fread(&saveData.optionValue, sizeof(int), 1, fp);
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    for (l = 0; l <= 6; l++) {
                        fread(&saveData.stageProgress[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_score00.dat", "rb");
    if (fp == NULL) {
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    saveData.highScore[i][j][k] = 10000000;
                }
            }
        }
    } else {
        for (i = 0; i <= 4; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 2; k++) {
                    fread(&saveData.highScore[i][j][k], sizeof(int), 1, fp);
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_score10.dat", "rb");
    if (fp == NULL) {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 39; k++) {
                    saveData.secondaryScore[i][j][k] = 10000;
                }
            }
        }
    } else {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 39; k++) {
                    fread(&saveData.secondaryScore[i][j][k], sizeof(int), 1, fp);
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_spell01.dat", "rb");
    if (fp == NULL) {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 159; k++) {
                    for (l = 0; l <= 1; l++) {
                        saveData.spellRecord[i][j][k][l] = 0;
                    }
                }
            }
        }
    } else {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 159; k++) {
                    for (l = 0; l <= 1; l++) {
                        fread(&saveData.spellRecord[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
    fp = fopen("th_kaikeidou_spell10.dat", "rb");
    if (fp == NULL) {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 39; k++) {
                    for (l = 0; l <= 1; l++) {
                        saveData.secondarySpellRecord[i][j][k][l] = 0;
                    }
                }
            }
        }
    } else {
        for (i = 0; i <= 2; i++) {
            for (j = 0; j <= 2; j++) {
                for (k = 0; k <= 39; k++) {
                    for (l = 0; l <= 1; l++) {
                        fread(&saveData.secondarySpellRecord[i][j][k][l], sizeof(int), 1, fp);
                    }
                }
            }
        }
        fclose(fp);
    }
    setMusicVolume(saveData.musicVolume);
    setEffectVolume(saveData.effectVolume);
}

#include "ui.h"
#include "DxLib.h"

void setMusicVolume(int percent)
{
    DxLib::ChangeVolumeSoundMem((int)(percent / 100.0 * 255.0), musicHandle);
}

void setEffectVolume(int percent)
{
    for (int i = 0; i < 100; i++)
        DxLib::ChangeVolumeSoundMem((int)(percent / 100.0 * 255.0), soundEffects[i]);
}

const char *musicTitle(int index)
{
    switch (index)
    {
    case 0: return "水面から出流る水底";
    case 1: return "大洋の風情　～ Fantastic Sea";
    case 2: return "捕らぬ狸の壺算用";
    case 3: return "大きな水塊の眺望";
    case 4: return "ナルコストリーム";
    case 5: return "海燕の鳴動　～ Natural Forecast";
    case 6: return "唄う座頭は天を仰ぎ見る";
    case 7: return "未開拓世界　～ インナースペース";
    case 8: return "サブマリン幻視幻覚";
    case 9: return "二百海里は宴もたけなわ　～ Prayed Feast";
    case 10: return "神造人魚は人間の夢を見るか？";
    case 11: return "活命の泉";
    case 12: return "深海七花　～ Forgotten Benefit";
    case 13: return "トリエステ号の足跡";
    case 14: return "旅人アイザックの胡蝶";
    case 15: return "干き汐の頃";
    case 16: return "海乙女の詩　～ Cobalt Dream";
    default: return "error";
    }
}

const char *themeDescription(int index)
{
    switch (index)
    {
    case 0: return "　タイトル画面のテーマです。";
    case 1: return "　１面のテーマです。";
    case 2: return "　須佐乃森　このはのテーマです。";
    case 3: return "　２面のテーマです。";
    case 4: return "　渦島　鳴子のテーマです。";
    case 5: return "　３面のテーマです。";
    case 6: return "　水無月　つばめのテーマです。";
    case 7: return "　４面のテーマです。";
    case 8: return "　深堂　香澄のテーマです。";
    case 9: return "　５面のテーマです。";
    case 10: return "　八百比　恵のテーマです。";
    case 11: return "　６面のテーマです。";
    case 12: return "　八百比　海琴のテーマです。";
    case 13: return "　エキストラステージのテーマです。";
    case 14: return "　観福宮　()70]-[!|v|￡のテーマです。";
    case 15: return "　エンディングのテーマです。";
    case 16: return "　スタッフロールのテーマです。";
    default: return "error";
    }
}

const char *keyName(int index)
{
    switch (index)
    {
    case 0: return " Left";
    case 1: return "Right";
    case 2: return "   Up";
    case 3: return " Down";
    case 4: return " Shot";
    case 5: return " Bomb";
    case 6: return " Slow";
    case 7: return "Pause";
    case 8: return " Skip";
    default: return "error";
    }
}

int keyAssignment(int index)
{
    switch (index)
    {
    case 0: return editPad.left;
    case 1: return editPad.right;
    case 2: return editPad.up;
    case 3: return editPad.down;
    case 4: return editPad.shot;
    case 5: return editPad.bomb;
    case 6: return editPad.slow;
    case 7: return editPad.pause;
    case 8: return editPad.skip;
    default: return 0;
    }
}

const char *stageName(int index)
{
    switch (index)
    {
    case 0: return "stage1";
    case 1: return "stage2";
    case 2: return "stage3";
    case 3: return "stage4";
    case 4: return "stage5";
    case 5: return "stage6";
    default: return "error";
    }
}

const char *bossName(int index)
{
    switch (index)
    {
    case 0: return "須佐乃森 このは";
    case 1: return "渦島 鳴子";
    case 2: return "雨津 ミヨ";
    case 3: return "水無月 つばめ";
    case 4: return "深堂 香澄";
    case 5: return "八百比 恵";
    case 6: return "八百比 海琴";
    case 7: return "観福宮 ()70]-[!|v|￡";
    default: return "error";
    }
}

void drawProjectWebsite(int x, int y)
{
    DxLib::SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
    DxLib::DrawFormatString(x, y, DxLib::GetColor(255, 255, 255), "http://rgbxyz.org/th_kaikeidou/top.html");
    DxLib::SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
}

void drawFanworkNotice(int x, int y)
{
    DxLib::SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
    DxLib::DrawFormatString(x, y, DxLib::GetColor(255, 255, 255), "東方二次創作");
    DxLib::SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
}
