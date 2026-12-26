#ifndef MENU_INTERACTION_CANDIDATE_H
#define MENU_INTERACTION_CANDIDATE_H
#include "../save-and-menu-state/save.h"
#include "../save-and-menu-state/bootstrap/bootstrap.h"
struct MenuLight { double x, y; int red, green, blue; };
struct MenuParticle { double x, y, vx, vy, scale; };
extern MenuLight menuLights[5];
extern MenuParticle menuParticles[50];
extern int sceneGraphs[8];
extern int titleFont, hintFont;
extern int confirmSound, cancelSound, moveSound;
void drawMenuTitle(const char *hint, const char *title);
void updateMenuParticles();
void drawMenuBackground();
void drawFPS(int x, int y);
void waitFrame();
void returnToTitle();
void updateOptions();
void drawOptionsScene();
void updateKeyConfig();
void drawKeyConfigScene();
#endif
