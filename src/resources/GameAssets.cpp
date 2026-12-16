#include "resources/Backgrounds.hpp"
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

    assets.boardFrame[0] = backend_.loadGraph("dat/img/board/frame00.png");
    assets.boardFrame[1] = backend_.loadGraph("dat/img/board/frame01.png");
    assets.boardFrame[2] = backend_.loadGraph("dat/img/board/frame02.png");
    assets.boardFrame[3] = backend_.loadGraph("dat/img/board/frame03.png");

    assets.focusRing = backend_.loadGraph("dat/img/char/atari.png");

    assets.spellResult[0] = backend_.loadGraph("dat/img/board/getSpell0.png");
    assets.spellResult[1] = backend_.loadGraph("dat/img/board/getSpell1.png");

    assets.dialoguePanel = backend_.loadGraph("dat/img/board/talkBack.png");

    assets.enemyMarker = backend_.loadGraph("dat/img/enemy/enemy.png");

    world_.assets.scenery[static_cast<unsigned>(Scenery::Credits)] = backend_.loadGraph(sourcePath(Scenery::Credits));

    assets.lifeStar = backend_.loadGraph("dat/img/board/starLife.png");

    assets.bombStar = backend_.loadGraph("dat/img/board/starBomb.png");

    assets.oxygenBar[0] = backend_.loadGraph("dat/img/board/lineO_Now.png");
    assets.oxygenBar[1] = backend_.loadGraph("dat/img/board/lineO_Max.png");

    assets.hydrogenBar[0] = backend_.loadGraph("dat/img/board/lineH_Now.png");
    assets.hydrogenBar[1] = backend_.loadGraph("dat/img/board/lineH_Max.png");

    assets.projectiles[0][0] = backend_.loadGraph("dat/img/tama/tama0_0.bmp");
    assets.projectiles[0][1] = backend_.loadGraph("dat/img/tama/tama0_1.bmp");
    assets.projectiles[1][0] = backend_.loadGraph("dat/img/tama/tama1_0.bmp");
    assets.projectiles[1][1] = backend_.loadGraph("dat/img/tama/tama1_1.bmp");
    assets.projectiles[1][2] = backend_.loadGraph("dat/img/tama/tama1_2.bmp");
    assets.projectiles[2][0] = backend_.loadGraph("dat/img/tama/tama2_0.bmp");
    assets.projectiles[2][1] = backend_.loadGraph("dat/img/tama/tama2_1.bmp");
    assets.projectiles[3][0] = backend_.loadGraph("dat/img/tama/tama3_0.bmp");
    assets.projectiles[3][1] = backend_.loadGraph("dat/img/tama/tama3_1.bmp");
    assets.projectiles[4][0] = backend_.loadGraph("dat/img/tama/tama4_0.bmp");
    assets.projectiles[4][1] = backend_.loadGraph("dat/img/tama/tama4_1.bmp");
    assets.projectiles[5][0] = backend_.loadGraph("dat/img/tama/tama5_0.bmp");
    assets.projectiles[9][0] = backend_.loadGraph("dat/img/tama/tama9_0.bmp");
    assets.projectiles[9][1] = backend_.loadGraph("dat/img/tama/tama9_1.bmp");
    assets.projectiles[10][0] = backend_.loadGraph("dat/img/tama/tama10_0.bmp");
    assets.projectiles[10][1] = backend_.loadGraph("dat/img/tama/tama10_1.bmp");
    assets.projectiles[11][0] = backend_.loadGraph("dat/img/tama/tama11_0.bmp");
    assets.projectiles[11][1] = backend_.loadGraph("dat/img/tama/tama11_1.bmp");
    assets.projectiles[12][0] = backend_.loadGraph("dat/img/tama/tama12_0.bmp");
    assets.projectiles[12][1] = backend_.loadGraph("dat/img/tama/tama12_1.bmp");
    assets.projectiles[16][0] = backend_.loadGraph("dat/img/tama/tama16_0.bmp");
    assets.projectiles[16][1] = backend_.loadGraph("dat/img/tama/tama16_1.bmp");
    assets.projectiles[17][0] = backend_.loadGraph("dat/img/tama/tama17_0.bmp");
    assets.projectiles[17][1] = backend_.loadGraph("dat/img/tama/tama17_1.bmp");
    assets.projectiles[18][0] = backend_.loadGraph("dat/img/tama/tama31_0.bmp");

    sheet(assets.players[0], "dat/img/char/p0.png", 12, 4, 3, 48, 48);
    sheet(assets.players[1], "dat/img/char/p1.png", 12, 4, 3, 48, 48);
    sheet(assets.players[2], "dat/img/char/p2.png", 12, 4, 3, 48, 48);

    assets.primaryShots[0] = backend_.loadGraph("dat/img/shot/main0.png");
    assets.primaryShots[1] = backend_.loadGraph("dat/img/shot/main1.png");
    assets.primaryShots[2] = backend_.loadGraph("dat/img/shot/main2.png");

    assets.weaponShots[0][0] = backend_.loadGraph("dat/img/shot/shot00.png");
    assets.weaponShots[0][1] = backend_.loadGraph("dat/img/shot/shot01.bmp");
    assets.weaponShots[0][2] = backend_.loadGraph("dat/img/shot/shot02.png");
    assets.weaponShots[1][0] = backend_.loadGraph("dat/img/shot/shot10.png");
    assets.weaponShots[1][1] = backend_.loadGraph("dat/img/shot/shot11.png");
    assets.weaponShots[1][2] = backend_.loadGraph("dat/img/shot/shot12.png");
    assets.weaponShots[2][1] = backend_.loadGraph("dat/img/shot/shot22_1.png");
    assets.weaponShots[2][2] = backend_.loadGraph("dat/img/shot/shot22_0.png");

    assets.options[0][0] = backend_.loadGraph("dat/img/shot/option00.png");
    assets.options[0][1] = backend_.loadGraph("dat/img/shot/option01.png");
    assets.options[0][2] = backend_.loadGraph("dat/img/shot/option02.png");
    assets.options[1][0] = backend_.loadGraph("dat/img/shot/option10.png");
    assets.options[1][1] = backend_.loadGraph("dat/img/shot/option11.png");
    assets.options[1][2] = backend_.loadGraph("dat/img/shot/option12.png");
    assets.options[2][2] = backend_.loadGraph("dat/img/shot/option22.png");

    assets.bombs[0][0] = backend_.loadGraph("dat/img/shot/bomb00.png");
    assets.bombs[0][1] = backend_.loadGraph("dat/img/shot/bomb01.png");
    assets.bombs[0][2] = backend_.loadGraph("dat/img/shot/bomb02.png");
    assets.bombs[1][0] = backend_.loadGraph("dat/img/shot/bomb10.png");
    assets.bombs[1][1] = backend_.loadGraph("dat/img/shot/bomb11.png");
    assets.bombs[1][2] = backend_.loadGraph("dat/img/shot/bomb12.png");
    assets.bombs[2][0] = backend_.loadGraph("dat/img/shot/bomb20.png");
    assets.bombs[2][2] = backend_.loadGraph("dat/img/shot/bomb22.png");

    assets.enemies[0][0] = backend_.loadGraph("dat/img/enemy/q00.png");
    assets.enemies[0][1] = backend_.loadGraph("dat/img/enemy/q01.png");
    assets.enemies[0][2] = backend_.loadGraph("dat/img/enemy/q02.png");
    assets.enemies[0][3] = backend_.loadGraph("dat/img/enemy/q03.png");
    assets.enemies[1][0] = backend_.loadGraph("dat/img/enemy/q10.png");
    assets.enemies[1][1] = backend_.loadGraph("dat/img/enemy/q11.png");
    assets.enemies[1][2] = backend_.loadGraph("dat/img/enemy/q12.png");
    assets.enemies[1][3] = backend_.loadGraph("dat/img/enemy/q13.png");
    assets.enemies[2][0] = backend_.loadGraph("dat/img/enemy/q20.png");
    assets.enemies[2][1] = backend_.loadGraph("dat/img/enemy/q21.png");
    assets.enemies[2][2] = backend_.loadGraph("dat/img/enemy/q22.png");
    assets.enemies[2][3] = backend_.loadGraph("dat/img/enemy/q23.png");
    assets.enemies[3][0] = backend_.loadGraph("dat/img/enemy/q30.png");
    assets.enemies[3][1] = backend_.loadGraph("dat/img/enemy/q31.png");
    assets.enemies[3][2] = backend_.loadGraph("dat/img/enemy/q32.png");
    assets.enemies[3][3] = backend_.loadGraph("dat/img/enemy/q33.png");
    assets.enemies[4][0] = backend_.loadGraph("dat/img/enemy/q40.png");
    assets.enemies[4][1] = backend_.loadGraph("dat/img/enemy/q41.png");
    assets.enemies[4][2] = backend_.loadGraph("dat/img/enemy/q42.png");
    assets.enemies[4][3] = backend_.loadGraph("dat/img/enemy/q43.png");
    assets.enemies[5][0] = backend_.loadGraph("dat/img/enemy/q50.png");
    assets.enemies[5][1] = backend_.loadGraph("dat/img/enemy/q51.png");
    assets.enemies[5][2] = backend_.loadGraph("dat/img/enemy/q52.png");
    assets.enemies[5][3] = backend_.loadGraph("dat/img/enemy/q53.png");

    sheet(assets.bosses[0], "dat/img/enemy/b0.png", 16, 4, 4, 83, 119);
    sheet(assets.bosses[1], "dat/img/enemy/b1.png", 16, 4, 4, 91, 110);
    sheet(assets.bosses[2], "dat/img/enemy/b2.png", 4, 4, 1, 67, 100);
    sheet(assets.bosses[3], "dat/img/enemy/b3.png", 16, 4, 4, 86, 100);
    sheet(assets.bosses[4], "dat/img/enemy/b4.png", 16, 4, 4, 84, 107);
    sheet(assets.bosses[5], "dat/img/enemy/b5.png", 16, 4, 4, 93, 111);
    sheet(assets.bosses[6], "dat/img/enemy/b6.png", 16, 4, 4, 114, 125);
    sheet(assets.bosses[7], "dat/img/enemy/b7.png", 16, 4, 4, 126, 96);
    sheet(assets.bosses[8], "dat/img/enemy/b10.png", 12, 4, 3, 63, 115);

    assets.bossPortraits[0][0] = backend_.loadGraph("dat/img/enemy/boss00.png");
    assets.bossPortraits[0][1] = backend_.loadGraph("dat/img/enemy/boss01.png");
    assets.bossPortraits[0][2] = backend_.loadGraph("dat/img/enemy/boss02.png");
    assets.bossPortraits[1][0] = backend_.loadGraph("dat/img/enemy/boss10.png");
    assets.bossPortraits[1][1] = backend_.loadGraph("dat/img/enemy/boss11.png");
    assets.bossPortraits[1][2] = backend_.loadGraph("dat/img/enemy/boss12.png");
    assets.bossPortraits[1][3] = backend_.loadGraph("dat/img/enemy/boss13.png");
    assets.bossPortraits[2][0] = backend_.loadGraph("dat/img/enemy/boss20.png");
    assets.bossPortraits[3][0] = backend_.loadGraph("dat/img/enemy/boss30.png");
    assets.bossPortraits[3][1] = backend_.loadGraph("dat/img/enemy/boss31.png");
    assets.bossPortraits[3][2] = backend_.loadGraph("dat/img/enemy/boss32.png");
    assets.bossPortraits[3][3] = backend_.loadGraph("dat/img/enemy/boss33.png");
    assets.bossPortraits[4][0] = backend_.loadGraph("dat/img/enemy/boss40.png");
    assets.bossPortraits[4][1] = backend_.loadGraph("dat/img/enemy/boss41.png");
    assets.bossPortraits[4][2] = backend_.loadGraph("dat/img/enemy/boss42.png");
    assets.bossPortraits[4][3] = backend_.loadGraph("dat/img/enemy/boss43.png");
    assets.bossPortraits[4][4] = backend_.loadGraph("dat/img/enemy/boss44.png");
    assets.bossPortraits[5][0] = backend_.loadGraph("dat/img/enemy/boss50.png");
    assets.bossPortraits[5][1] = backend_.loadGraph("dat/img/enemy/boss51.png");
    assets.bossPortraits[5][2] = backend_.loadGraph("dat/img/enemy/boss52.png");
    assets.bossPortraits[5][3] = backend_.loadGraph("dat/img/enemy/boss53.png");
    assets.bossPortraits[5][4] = backend_.loadGraph("dat/img/enemy/boss54.png");
    assets.bossPortraits[6][0] = backend_.loadGraph("dat/img/enemy/boss60.png");
    assets.bossPortraits[6][1] = backend_.loadGraph("dat/img/enemy/boss61.png");
    assets.bossPortraits[6][2] = backend_.loadGraph("dat/img/enemy/boss62.png");
    assets.bossPortraits[6][3] = backend_.loadGraph("dat/img/enemy/boss63.png");
    assets.bossPortraits[7][0] = backend_.loadGraph("dat/img/enemy/boss70.png");
    assets.bossPortraits[7][1] = backend_.loadGraph("dat/img/enemy/boss71.png");
    assets.bossPortraits[7][2] = backend_.loadGraph("dat/img/enemy/boss72.png");
    assets.bossPortraits[7][3] = backend_.loadGraph("dat/img/enemy/boss73.png");
    assets.bossPortraits[7][4] = backend_.loadGraph("dat/img/enemy/boss74.png");

    assets.bossMarkers[0] = backend_.loadGraph("dat/img/enemy/red.png");
    assets.bossMarkers[1] = backend_.loadGraph("dat/img/enemy/blue.png");

    assets.bossNames[0] = backend_.loadGraph("dat/img/enemy/name0.png");
    assets.bossNames[1] = backend_.loadGraph("dat/img/enemy/name1.png");
    assets.bossNames[2] = backend_.loadGraph("dat/img/enemy/name2.png");
    assets.bossNames[3] = backend_.loadGraph("dat/img/enemy/name3.png");
    assets.bossNames[4] = backend_.loadGraph("dat/img/enemy/name4.png");
    assets.bossNames[5] = backend_.loadGraph("dat/img/enemy/name5.png");
    assets.bossNames[6] = backend_.loadGraph("dat/img/enemy/name6.png");

    assets.playerPortraits[0][0] = backend_.loadGraph("dat/img/char/player00.png");
    assets.playerPortraits[0][1] = backend_.loadGraph("dat/img/char/player01.png");
    assets.playerPortraits[0][2] = backend_.loadGraph("dat/img/char/player02.png");
    assets.playerPortraits[0][3] = backend_.loadGraph("dat/img/char/player03.png");
    assets.playerPortraits[0][4] = backend_.loadGraph("dat/img/char/player04.png");
    assets.playerPortraits[0][5] = backend_.loadGraph("dat/img/char/player05.png");
    assets.playerPortraits[0][6] = backend_.loadGraph("dat/img/char/player06.png");
    assets.playerPortraits[0][7] = backend_.loadGraph("dat/img/char/player07.png");
    assets.playerPortraits[1][0] = backend_.loadGraph("dat/img/char/player10.png");
    assets.playerPortraits[1][1] = backend_.loadGraph("dat/img/char/player11.png");
    assets.playerPortraits[1][2] = backend_.loadGraph("dat/img/char/player12.png");
    assets.playerPortraits[1][3] = backend_.loadGraph("dat/img/char/player13.png");
    assets.playerPortraits[1][4] = backend_.loadGraph("dat/img/char/player14.png");
    assets.playerPortraits[1][5] = backend_.loadGraph("dat/img/char/player15.png");
    assets.playerPortraits[1][6] = backend_.loadGraph("dat/img/char/player16.png");
    assets.playerPortraits[1][7] = backend_.loadGraph("dat/img/char/player17.png");
    assets.playerPortraits[2][0] = backend_.loadGraph("dat/img/char/player20.png");
    assets.playerPortraits[2][1] = backend_.loadGraph("dat/img/char/player21.png");
    assets.playerPortraits[2][2] = backend_.loadGraph("dat/img/char/player22.png");
    assets.playerPortraits[2][3] = backend_.loadGraph("dat/img/char/player23.png");
    assets.playerPortraits[2][4] = backend_.loadGraph("dat/img/char/player24.png");
    assets.playerPortraits[2][5] = backend_.loadGraph("dat/img/char/player25.png");
    assets.playerPortraits[2][6] = backend_.loadGraph("dat/img/char/player26.png");
    assets.playerPortraits[2][7] = backend_.loadGraph("dat/img/char/player27.png");

    assets.items[0] = backend_.loadGraph("dat/img/item/item00.png");
    assets.items[1] = backend_.loadGraph("dat/img/item/item01.png");
    assets.items[2] = backend_.loadGraph("dat/img/item/item02.png");
    assets.items[3] = backend_.loadGraph("dat/img/item/item10.png");
    assets.items[4] = backend_.loadGraph("dat/img/item/item20.png");
    assets.items[5] = backend_.loadGraph("dat/img/item/item21.png");
    assets.items[6] = backend_.loadGraph("dat/img/item/item30.png");
    assets.items[7] = backend_.loadGraph("dat/img/item/item31.png");

    assets.endings[0][0] = backend_.loadGraph("dat/img/ending/reimu good 1.png");
    assets.endings[0][1] = backend_.loadGraph("dat/img/ending/reimu good 2.png");
    assets.endings[0][2] = backend_.loadGraph("dat/img/ending/reimu good 3.png");
    assets.endings[0][3] = backend_.loadGraph("dat/img/ending/reimu bad 1.png");
    assets.endings[0][4] = backend_.loadGraph("dat/img/ending/reimu bad 2.png");
    assets.endings[1][0] = backend_.loadGraph("dat/img/ending/marisa good 1.png");
    assets.endings[1][1] = backend_.loadGraph("dat/img/ending/marisa good 2.png");
    assets.endings[1][2] = backend_.loadGraph("dat/img/ending/marisa good 3.png");
    assets.endings[1][3] = backend_.loadGraph("dat/img/ending/marisa bad 1.png");
    assets.endings[1][4] = backend_.loadGraph("dat/img/ending/marisa bad 2.png");
    assets.endings[2][0] = backend_.loadGraph("dat/img/ending/sanae good 1.png");
    assets.endings[2][1] = backend_.loadGraph("dat/img/ending/sanae good 2.png");
    assets.endings[2][2] = backend_.loadGraph("dat/img/ending/sanae good 3.png");
    assets.endings[2][3] = backend_.loadGraph("dat/img/ending/sanae bad 1.png");
    assets.endings[2][4] = backend_.loadGraph("dat/img/ending/sanae bad 2.png");

    assets.menuObjects[0] = backend_.loadGraph("dat/img/menu/title00.png");
    assets.menuObjects[1] = backend_.loadGraph("dat/img/menu/title01.png");
    assets.menuObjects[2] = backend_.loadGraph("dat/img/menu/title02.png");
    assets.menuObjects[3] = backend_.loadGraph("dat/img/menu/title03.png");
    assets.menuObjects[4] = backend_.loadGraph("dat/img/menu/title04.png");

    assets.difficulties[0] = backend_.loadGraph("dat/img/menu/level0.png");
    assets.difficulties[1] = backend_.loadGraph("dat/img/menu/level1.png");
    assets.difficulties[2] = backend_.loadGraph("dat/img/menu/level2.png");
    assets.difficulties[3] = backend_.loadGraph("dat/img/menu/level3.png");
    assets.difficulties[4] = backend_.loadGraph("dat/img/menu/level4.png");
    assets.difficulties[5] = backend_.loadGraph("dat/img/menu/level5.png");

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

    for (unsigned i = 0; i < static_cast<unsigned>(Scenery::Reimu); ++i) {
        if (i != static_cast<unsigned>(Scenery::Credits))
            assets.scenery[i] = backend_.loadGraph(sourcePath(static_cast<Scenery>(i)));
    }

    const U se = music_presentation_detail::volume(world_.savedata.options.effectVolume, 24);
    for (const auto handle : assets.sounds) if (handle) set_volume(se, handle);
    world_.stage.difficulty = 1;
}
}
