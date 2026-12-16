#include "resources/StageTitles.hpp"
#include "game/session/GameHost.hpp"

namespace kaikeidou {
void GameHost::load_assets() {
    auto& assets = world_.assets;
    const auto sheet = [&](auto& frames, std::string_view path, U count, U columns, U rows, U width, U height) {
        backend_.loadSheet(path,{count,columns,width,height},frames.data());
    };
    const auto font = [&](U size, U thickness, U style) {
        return backend_.createFont(size,thickness,style);
    };

    assets.boardFrame[0] = load_graph("dat/img/board/frame00.png", 0);
    assets.boardFrame[1] = load_graph("dat/img/board/frame01.png", 0);
    assets.boardFrame[2] = load_graph("dat/img/board/frame02.png", 0);
    assets.boardFrame[3] = load_graph("dat/img/board/frame03.png", 0);

    assets.focusRing = load_graph("dat/img/char/atari.png", 0);

    assets.spellResult[0] = load_graph("dat/img/board/getSpell0.png", 0);
    assets.spellResult[1] = load_graph("dat/img/board/getSpell1.png", 0);

    assets.dialoguePanel = load_graph("dat/img/board/talkBack.png", 0);

    assets.enemyMarker = load_graph("dat/img/enemy/enemy.png", 0);

    assets.creditsBackground = load_graph("dat/img/back/back610.jpg", 0);

    assets.lifeStar = load_graph("dat/img/board/starLife.png", 0);

    assets.bombStar = load_graph("dat/img/board/starBomb.png", 0);

    assets.oxygenBar[0] = load_graph("dat/img/board/lineO_Now.png", 0);
    assets.oxygenBar[1] = load_graph("dat/img/board/lineO_Max.png", 0);

    assets.hydrogenBar[0] = load_graph("dat/img/board/lineH_Now.png", 0);
    assets.hydrogenBar[1] = load_graph("dat/img/board/lineH_Max.png", 0);

    assets.projectiles[0][0] = load_graph("dat/img/tama/tama0_0.bmp", 0);
    assets.projectiles[0][1] = load_graph("dat/img/tama/tama0_1.bmp", 0);
    assets.projectiles[1][0] = load_graph("dat/img/tama/tama1_0.bmp", 0);
    assets.projectiles[1][1] = load_graph("dat/img/tama/tama1_1.bmp", 0);
    assets.projectiles[1][2] = load_graph("dat/img/tama/tama1_2.bmp", 0);
    assets.projectiles[2][0] = load_graph("dat/img/tama/tama2_0.bmp", 0);
    assets.projectiles[2][1] = load_graph("dat/img/tama/tama2_1.bmp", 0);
    assets.projectiles[3][0] = load_graph("dat/img/tama/tama3_0.bmp", 0);
    assets.projectiles[3][1] = load_graph("dat/img/tama/tama3_1.bmp", 0);
    assets.projectiles[4][0] = load_graph("dat/img/tama/tama4_0.bmp", 0);
    assets.projectiles[4][1] = load_graph("dat/img/tama/tama4_1.bmp", 0);
    assets.projectiles[5][0] = load_graph("dat/img/tama/tama5_0.bmp", 0);
    assets.projectiles[9][0] = load_graph("dat/img/tama/tama9_0.bmp", 0);
    assets.projectiles[9][1] = load_graph("dat/img/tama/tama9_1.bmp", 0);
    assets.projectiles[10][0] = load_graph("dat/img/tama/tama10_0.bmp", 0);
    assets.projectiles[10][1] = load_graph("dat/img/tama/tama10_1.bmp", 0);
    assets.projectiles[11][0] = load_graph("dat/img/tama/tama11_0.bmp", 0);
    assets.projectiles[11][1] = load_graph("dat/img/tama/tama11_1.bmp", 0);
    assets.projectiles[12][0] = load_graph("dat/img/tama/tama12_0.bmp", 0);
    assets.projectiles[12][1] = load_graph("dat/img/tama/tama12_1.bmp", 0);
    assets.projectiles[16][0] = load_graph("dat/img/tama/tama16_0.bmp", 0);
    assets.projectiles[16][1] = load_graph("dat/img/tama/tama16_1.bmp", 0);
    assets.projectiles[17][0] = load_graph("dat/img/tama/tama17_0.bmp", 0);
    assets.projectiles[17][1] = load_graph("dat/img/tama/tama17_1.bmp", 0);
    assets.projectiles[18][0] = load_graph("dat/img/tama/tama31_0.bmp", 0);

    sheet(assets.players[0], "dat/img/char/p0.png", 12, 4, 3, 48, 48);
    sheet(assets.players[1], "dat/img/char/p1.png", 12, 4, 3, 48, 48);
    sheet(assets.players[2], "dat/img/char/p2.png", 12, 4, 3, 48, 48);

    assets.primaryShots[0] = load_graph("dat/img/shot/main0.png", 0);
    assets.primaryShots[1] = load_graph("dat/img/shot/main1.png", 0);
    assets.primaryShots[2] = load_graph("dat/img/shot/main2.png", 0);

    assets.weaponShots[0][0] = load_graph("dat/img/shot/shot00.png", 0);
    assets.weaponShots[0][1] = load_graph("dat/img/shot/shot01.bmp", 0);
    assets.weaponShots[0][2] = load_graph("dat/img/shot/shot02.png", 0);
    assets.weaponShots[1][0] = load_graph("dat/img/shot/shot10.png", 0);
    assets.weaponShots[1][1] = load_graph("dat/img/shot/shot11.png", 0);
    assets.weaponShots[1][2] = load_graph("dat/img/shot/shot12.png", 0);
    assets.weaponShots[2][1] = load_graph("dat/img/shot/shot22_1.png", 0);
    assets.weaponShots[2][2] = load_graph("dat/img/shot/shot22_0.png", 0);

    assets.options[0][0] = load_graph("dat/img/shot/option00.png", 0);
    assets.options[0][1] = load_graph("dat/img/shot/option01.png", 0);
    assets.options[0][2] = load_graph("dat/img/shot/option02.png", 0);
    assets.options[1][0] = load_graph("dat/img/shot/option10.png", 0);
    assets.options[1][1] = load_graph("dat/img/shot/option11.png", 0);
    assets.options[1][2] = load_graph("dat/img/shot/option12.png", 0);
    assets.options[2][2] = load_graph("dat/img/shot/option22.png", 0);

    assets.bombs[0][0] = load_graph("dat/img/shot/bomb00.png", 0);
    assets.bombs[0][1] = load_graph("dat/img/shot/bomb01.png", 0);
    assets.bombs[0][2] = load_graph("dat/img/shot/bomb02.png", 0);
    assets.bombs[1][0] = load_graph("dat/img/shot/bomb10.png", 0);
    assets.bombs[1][1] = load_graph("dat/img/shot/bomb11.png", 0);
    assets.bombs[1][2] = load_graph("dat/img/shot/bomb12.png", 0);
    assets.bombs[2][0] = load_graph("dat/img/shot/bomb20.png", 0);
    assets.bombs[2][2] = load_graph("dat/img/shot/bomb22.png", 0);

    assets.enemies[0][0] = load_graph("dat/img/enemy/q00.png", 0);
    assets.enemies[0][1] = load_graph("dat/img/enemy/q01.png", 0);
    assets.enemies[0][2] = load_graph("dat/img/enemy/q02.png", 0);
    assets.enemies[0][3] = load_graph("dat/img/enemy/q03.png", 0);
    assets.enemies[1][0] = load_graph("dat/img/enemy/q10.png", 0);
    assets.enemies[1][1] = load_graph("dat/img/enemy/q11.png", 0);
    assets.enemies[1][2] = load_graph("dat/img/enemy/q12.png", 0);
    assets.enemies[1][3] = load_graph("dat/img/enemy/q13.png", 0);
    assets.enemies[2][0] = load_graph("dat/img/enemy/q20.png", 0);
    assets.enemies[2][1] = load_graph("dat/img/enemy/q21.png", 0);
    assets.enemies[2][2] = load_graph("dat/img/enemy/q22.png", 0);
    assets.enemies[2][3] = load_graph("dat/img/enemy/q23.png", 0);
    assets.enemies[3][0] = load_graph("dat/img/enemy/q30.png", 0);
    assets.enemies[3][1] = load_graph("dat/img/enemy/q31.png", 0);
    assets.enemies[3][2] = load_graph("dat/img/enemy/q32.png", 0);
    assets.enemies[3][3] = load_graph("dat/img/enemy/q33.png", 0);
    assets.enemies[4][0] = load_graph("dat/img/enemy/q40.png", 0);
    assets.enemies[4][1] = load_graph("dat/img/enemy/q41.png", 0);
    assets.enemies[4][2] = load_graph("dat/img/enemy/q42.png", 0);
    assets.enemies[4][3] = load_graph("dat/img/enemy/q43.png", 0);
    assets.enemies[5][0] = load_graph("dat/img/enemy/q50.png", 0);
    assets.enemies[5][1] = load_graph("dat/img/enemy/q51.png", 0);
    assets.enemies[5][2] = load_graph("dat/img/enemy/q52.png", 0);
    assets.enemies[5][3] = load_graph("dat/img/enemy/q53.png", 0);

    sheet(assets.bosses[0], "dat/img/enemy/b0.png", 16, 4, 4, 83, 119);
    sheet(assets.bosses[1], "dat/img/enemy/b1.png", 16, 4, 4, 91, 110);
    sheet(assets.bosses[2], "dat/img/enemy/b2.png", 4, 4, 1, 67, 100);
    sheet(assets.bosses[3], "dat/img/enemy/b3.png", 16, 4, 4, 86, 100);
    sheet(assets.bosses[4], "dat/img/enemy/b4.png", 16, 4, 4, 84, 107);
    sheet(assets.bosses[5], "dat/img/enemy/b5.png", 16, 4, 4, 93, 111);
    sheet(assets.bosses[6], "dat/img/enemy/b6.png", 16, 4, 4, 114, 125);
    sheet(assets.bosses[7], "dat/img/enemy/b7.png", 16, 4, 4, 126, 96);
    sheet(assets.bosses[8], "dat/img/enemy/b10.png", 12, 4, 3, 63, 115);

    assets.bossPortraits[0][0] = load_graph("dat/img/enemy/boss00.png", 0);
    assets.bossPortraits[0][1] = load_graph("dat/img/enemy/boss01.png", 0);
    assets.bossPortraits[0][2] = load_graph("dat/img/enemy/boss02.png", 0);
    assets.bossPortraits[1][0] = load_graph("dat/img/enemy/boss10.png", 0);
    assets.bossPortraits[1][1] = load_graph("dat/img/enemy/boss11.png", 0);
    assets.bossPortraits[1][2] = load_graph("dat/img/enemy/boss12.png", 0);
    assets.bossPortraits[1][3] = load_graph("dat/img/enemy/boss13.png", 0);
    assets.bossPortraits[2][0] = load_graph("dat/img/enemy/boss20.png", 0);
    assets.bossPortraits[3][0] = load_graph("dat/img/enemy/boss30.png", 0);
    assets.bossPortraits[3][1] = load_graph("dat/img/enemy/boss31.png", 0);
    assets.bossPortraits[3][2] = load_graph("dat/img/enemy/boss32.png", 0);
    assets.bossPortraits[3][3] = load_graph("dat/img/enemy/boss33.png", 0);
    assets.bossPortraits[4][0] = load_graph("dat/img/enemy/boss40.png", 0);
    assets.bossPortraits[4][1] = load_graph("dat/img/enemy/boss41.png", 0);
    assets.bossPortraits[4][2] = load_graph("dat/img/enemy/boss42.png", 0);
    assets.bossPortraits[4][3] = load_graph("dat/img/enemy/boss43.png", 0);
    assets.bossPortraits[4][4] = load_graph("dat/img/enemy/boss44.png", 0);
    assets.bossPortraits[5][0] = load_graph("dat/img/enemy/boss50.png", 0);
    assets.bossPortraits[5][1] = load_graph("dat/img/enemy/boss51.png", 0);
    assets.bossPortraits[5][2] = load_graph("dat/img/enemy/boss52.png", 0);
    assets.bossPortraits[5][3] = load_graph("dat/img/enemy/boss53.png", 0);
    assets.bossPortraits[5][4] = load_graph("dat/img/enemy/boss54.png", 0);
    assets.bossPortraits[6][0] = load_graph("dat/img/enemy/boss60.png", 0);
    assets.bossPortraits[6][1] = load_graph("dat/img/enemy/boss61.png", 0);
    assets.bossPortraits[6][2] = load_graph("dat/img/enemy/boss62.png", 0);
    assets.bossPortraits[6][3] = load_graph("dat/img/enemy/boss63.png", 0);
    assets.bossPortraits[7][0] = load_graph("dat/img/enemy/boss70.png", 0);
    assets.bossPortraits[7][1] = load_graph("dat/img/enemy/boss71.png", 0);
    assets.bossPortraits[7][2] = load_graph("dat/img/enemy/boss72.png", 0);
    assets.bossPortraits[7][3] = load_graph("dat/img/enemy/boss73.png", 0);
    assets.bossPortraits[7][4] = load_graph("dat/img/enemy/boss74.png", 0);

    assets.bossMarkers[0] = load_graph("dat/img/enemy/red.png", 0);
    assets.bossMarkers[1] = load_graph("dat/img/enemy/blue.png", 0);

    assets.bossNames[0] = load_graph("dat/img/enemy/name0.png", 0);
    assets.bossNames[1] = load_graph("dat/img/enemy/name1.png", 0);
    assets.bossNames[2] = load_graph("dat/img/enemy/name2.png", 0);
    assets.bossNames[3] = load_graph("dat/img/enemy/name3.png", 0);
    assets.bossNames[4] = load_graph("dat/img/enemy/name4.png", 0);
    assets.bossNames[5] = load_graph("dat/img/enemy/name5.png", 0);
    assets.bossNames[6] = load_graph("dat/img/enemy/name6.png", 0);

    assets.playerPortraits[0][0] = load_graph("dat/img/char/player00.png", 0);
    assets.playerPortraits[0][1] = load_graph("dat/img/char/player01.png", 0);
    assets.playerPortraits[0][2] = load_graph("dat/img/char/player02.png", 0);
    assets.playerPortraits[0][3] = load_graph("dat/img/char/player03.png", 0);
    assets.playerPortraits[0][4] = load_graph("dat/img/char/player04.png", 0);
    assets.playerPortraits[0][5] = load_graph("dat/img/char/player05.png", 0);
    assets.playerPortraits[0][6] = load_graph("dat/img/char/player06.png", 0);
    assets.playerPortraits[0][7] = load_graph("dat/img/char/player07.png", 0);
    assets.playerPortraits[1][0] = load_graph("dat/img/char/player10.png", 0);
    assets.playerPortraits[1][1] = load_graph("dat/img/char/player11.png", 0);
    assets.playerPortraits[1][2] = load_graph("dat/img/char/player12.png", 0);
    assets.playerPortraits[1][3] = load_graph("dat/img/char/player13.png", 0);
    assets.playerPortraits[1][4] = load_graph("dat/img/char/player14.png", 0);
    assets.playerPortraits[1][5] = load_graph("dat/img/char/player15.png", 0);
    assets.playerPortraits[1][6] = load_graph("dat/img/char/player16.png", 0);
    assets.playerPortraits[1][7] = load_graph("dat/img/char/player17.png", 0);
    assets.playerPortraits[2][0] = load_graph("dat/img/char/player20.png", 0);
    assets.playerPortraits[2][1] = load_graph("dat/img/char/player21.png", 0);
    assets.playerPortraits[2][2] = load_graph("dat/img/char/player22.png", 0);
    assets.playerPortraits[2][3] = load_graph("dat/img/char/player23.png", 0);
    assets.playerPortraits[2][4] = load_graph("dat/img/char/player24.png", 0);
    assets.playerPortraits[2][5] = load_graph("dat/img/char/player25.png", 0);
    assets.playerPortraits[2][6] = load_graph("dat/img/char/player26.png", 0);
    assets.playerPortraits[2][7] = load_graph("dat/img/char/player27.png", 0);

    assets.items[0] = load_graph("dat/img/item/item00.png", 0);
    assets.items[1] = load_graph("dat/img/item/item01.png", 0);
    assets.items[2] = load_graph("dat/img/item/item02.png", 0);
    assets.items[3] = load_graph("dat/img/item/item10.png", 0);
    assets.items[4] = load_graph("dat/img/item/item20.png", 0);
    assets.items[5] = load_graph("dat/img/item/item21.png", 0);
    assets.items[6] = load_graph("dat/img/item/item30.png", 0);
    assets.items[7] = load_graph("dat/img/item/item31.png", 0);

    assets.endings[0][0] = load_graph("dat/img/ending/reimu good 1.png", 0);
    assets.endings[0][1] = load_graph("dat/img/ending/reimu good 2.png", 0);
    assets.endings[0][2] = load_graph("dat/img/ending/reimu good 3.png", 0);
    assets.endings[0][3] = load_graph("dat/img/ending/reimu bad 1.png", 0);
    assets.endings[0][4] = load_graph("dat/img/ending/reimu bad 2.png", 0);
    assets.endings[1][0] = load_graph("dat/img/ending/marisa good 1.png", 0);
    assets.endings[1][1] = load_graph("dat/img/ending/marisa good 2.png", 0);
    assets.endings[1][2] = load_graph("dat/img/ending/marisa good 3.png", 0);
    assets.endings[1][3] = load_graph("dat/img/ending/marisa bad 1.png", 0);
    assets.endings[1][4] = load_graph("dat/img/ending/marisa bad 2.png", 0);
    assets.endings[2][0] = load_graph("dat/img/ending/sanae good 1.png", 0);
    assets.endings[2][1] = load_graph("dat/img/ending/sanae good 2.png", 0);
    assets.endings[2][2] = load_graph("dat/img/ending/sanae good 3.png", 0);
    assets.endings[2][3] = load_graph("dat/img/ending/sanae bad 1.png", 0);
    assets.endings[2][4] = load_graph("dat/img/ending/sanae bad 2.png", 0);

    assets.menuObjects[0] = load_graph("dat/img/menu/title00.png", 0);
    assets.menuObjects[1] = load_graph("dat/img/menu/title01.png", 0);
    assets.menuObjects[2] = load_graph("dat/img/menu/title02.png", 0);
    assets.menuObjects[3] = load_graph("dat/img/menu/title03.png", 0);
    assets.menuObjects[4] = load_graph("dat/img/menu/title04.png", 0);

    assets.difficulties[0] = load_graph("dat/img/menu/level0.png", 0);
    assets.difficulties[1] = load_graph("dat/img/menu/level1.png", 0);
    assets.difficulties[2] = load_graph("dat/img/menu/level2.png", 0);
    assets.difficulties[3] = load_graph("dat/img/menu/level3.png", 0);
    assets.difficulties[4] = load_graph("dat/img/menu/level4.png", 0);
    assets.difficulties[5] = load_graph("dat/img/menu/level5.png", 0);

    assets.sounds[0] = load_sound("dat/se/ok.wav", 3, ~0u);
    assets.sounds[1] = load_sound("dat/se/back.wav", 3, ~0u);
    assets.sounds[2] = load_sound("dat/se/select.wav", 3, ~0u);
    assets.sounds[11] = load_sound("dat/se/pDeath.wav", 3, ~0u);
    assets.sounds[14] = load_sound("dat/se/graze.wav", 3, ~0u);
    assets.sounds[15] = load_sound("dat/se/powerUp.wav", 3, ~0u);
    assets.sounds[16] = load_sound("dat/se/oUp.wav", 3, ~0u);
    assets.sounds[17] = load_sound("dat/se/hUp.wav", 3, ~0u);
    assets.sounds[18] = load_sound("dat/se/awa00.wav", 3, ~0u);
    assets.sounds[21] = load_sound("dat/se/qDeath.wav", 3, ~0u);
    assets.sounds[22] = load_sound("dat/se/qHit.wav", 3, ~0u);
    assets.sounds[23] = load_sound("dat/se/tame.wav", 3, ~0u);
    assets.sounds[30] = load_sound("dat/se/bDeath.wav", 3, ~0u);
    assets.sounds[43] = load_sound("dat/se/qShot02.wav", 3, ~0u);
    assets.sounds[44] = load_sound("dat/se/maborosiKirikae.wav", 3, ~0u);

    assets.fonts[0] = font(26, 3, 3);
    assets.fonts[1] = font(40, 6, 2);
    assets.fonts[2] = font(22, 6, 2);
    assets.fonts[3] = font(36, 5, 3);
    assets.fonts[4] = font(16, 5, 0);
    assets.fonts[5] = font(28, 5, 3);
    assets.fonts[6] = font(21, 8, 3);
    assets.fonts[7] = font(17, 6, 3);
    assets.fonts[8] = font(21, 14, 3);
    assets.fonts[9] = font(18, 7, 3);
    assets.fonts[10] = font(14, 3, 3);
    assets.fonts[11] = font(16, 0, 2);
    assets.fonts[12] = font(10, 1, 0);
    assets.fonts[13] = font(16, 5, 2);
    assets.fonts[14] = font(16, 0, 2);
    assets.fonts[15] = font(24, 8, 3);
    assets.fonts[16] = font(17, 5, 1);

    for (unsigned i = 0; i < assets.stageTitles.size(); ++i)
        assets.stageTitles[i] = backend_.loadGraph(stage_title_paths[i]);
    assets.stageThreeTitle[0] = assets.stageTitles[2];
    for (unsigned i = 1; i < assets.stageThreeTitle.size(); ++i)
        assets.stageThreeTitle[i] = backend_.loadGraph(stage_title_animation_paths[i]);
    for (unsigned i = 0; i < assets.staff.size(); ++i)
        assets.staff[i] = backend_.loadGraph(staffPaths[i]);

    const U se = music_presentation_detail::volume(world_.savedata.options.effectVolume, 24);
    for (const auto handle : assets.sounds) if (handle) set_volume(se, handle);
    world_.stage.difficulty = 1;
}
}
