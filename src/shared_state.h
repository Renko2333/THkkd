#pragma once
#include <stddef.h>

struct ScreenShakeState {
    int shakeActive;
    int shakeFrames;
    unsigned char unrecovered8[4]; // within independently observed complete reset span
    int shakeStrength;
    double screenOffsetX;
    double screenOffsetY;
};
extern ScreenShakeState shakeState;
typedef char ScreenShakeState_size[(sizeof(ScreenShakeState)==32)?1:-1];
typedef char ScreenShakeState_shakeActive_offset[(offsetof(ScreenShakeState,shakeActive)==0)?1:-1];
typedef char ScreenShakeState_shakeFrames_offset[(offsetof(ScreenShakeState,shakeFrames)==4)?1:-1];
typedef char ScreenShakeState_shakeStrength_offset[(offsetof(ScreenShakeState,shakeStrength)==12)?1:-1];
typedef char ScreenShakeState_screenOffsetX_offset[(offsetof(ScreenShakeState,screenOffsetX)==16)?1:-1];
typedef char ScreenShakeState_screenOffsetY_offset[(offsetof(ScreenShakeState,screenOffsetY)==24)?1:-1];

struct BossPhaseState {
    int specialIndex;
    int specialData;
    int specialFlag;
    unsigned char unrecovered12[4]; // within independently observed complete reset span
    int specialKind;
    unsigned char unrecovered20[4]; // within independently observed complete reset span
    int specialEnabled;
    int specialDisplayValue;
    int specialStatus;
    unsigned char unrecovered36[52]; // within independently observed complete reset span
    int specialCounter;
    int phaseMiss;
    int phaseBomb;
    int phaseSeconds;
    int phaseFrame;
    int phaseDuration;
    int damageDelay;
    int phaseTitleActive;
    char phaseDisplayName[64];
    char bossDisplayName[32];
    double titleX;
    double titleY;
    double titleSlide;
    double titleOpacity;
    int introMode;
    int effectMode;
    int introVariant;
    unsigned char unrecovered260[4]; // within independently observed complete reset span
    double introPercent;
    double introOffset;
    double introAngle;
    double introVelocity;
    double introDamping;
    double effectX;
    double effectY;
    double effectScale;
    double effectDecay;
    int phaseResult;
    int phaseResultTimer;
    int bonus;
    int bonusDecay;
    int specialLevel;
    int spellRecordIndex;
    unsigned char unrecovered360[80]; // exact verified original reset extent
};
extern BossPhaseState bossState;
typedef char BossPhaseState_size[(sizeof(BossPhaseState)==440)?1:-1];
typedef char BossPhaseState_specialIndex_offset[(offsetof(BossPhaseState,specialIndex)==0)?1:-1];
typedef char BossPhaseState_specialData_offset[(offsetof(BossPhaseState,specialData)==4)?1:-1];
typedef char BossPhaseState_specialFlag_offset[(offsetof(BossPhaseState,specialFlag)==8)?1:-1];
typedef char BossPhaseState_specialKind_offset[(offsetof(BossPhaseState,specialKind)==16)?1:-1];
typedef char BossPhaseState_specialEnabled_offset[(offsetof(BossPhaseState,specialEnabled)==24)?1:-1];
typedef char BossPhaseState_specialDisplayValue_offset[(offsetof(BossPhaseState,specialDisplayValue)==28)?1:-1];
typedef char BossPhaseState_specialStatus_offset[(offsetof(BossPhaseState,specialStatus)==32)?1:-1];
typedef char BossPhaseState_specialCounter_offset[(offsetof(BossPhaseState,specialCounter)==88)?1:-1];
typedef char BossPhaseState_phaseMiss_offset[(offsetof(BossPhaseState,phaseMiss)==92)?1:-1];
typedef char BossPhaseState_phaseBomb_offset[(offsetof(BossPhaseState,phaseBomb)==96)?1:-1];
typedef char BossPhaseState_phaseSeconds_offset[(offsetof(BossPhaseState,phaseSeconds)==100)?1:-1];
typedef char BossPhaseState_phaseFrame_offset[(offsetof(BossPhaseState,phaseFrame)==104)?1:-1];
typedef char BossPhaseState_phaseDuration_offset[(offsetof(BossPhaseState,phaseDuration)==108)?1:-1];
typedef char BossPhaseState_damageDelay_offset[(offsetof(BossPhaseState,damageDelay)==112)?1:-1];
typedef char BossPhaseState_phaseTitleActive_offset[(offsetof(BossPhaseState,phaseTitleActive)==116)?1:-1];
typedef char BossPhaseState_phaseDisplayName_offset[(offsetof(BossPhaseState,phaseDisplayName)==120)?1:-1];
typedef char BossPhaseState_bossDisplayName_offset[(offsetof(BossPhaseState,bossDisplayName)==184)?1:-1];
typedef char BossPhaseState_titleX_offset[(offsetof(BossPhaseState,titleX)==216)?1:-1];
typedef char BossPhaseState_titleY_offset[(offsetof(BossPhaseState,titleY)==224)?1:-1];
typedef char BossPhaseState_titleSlide_offset[(offsetof(BossPhaseState,titleSlide)==232)?1:-1];
typedef char BossPhaseState_titleOpacity_offset[(offsetof(BossPhaseState,titleOpacity)==240)?1:-1];
typedef char BossPhaseState_introMode_offset[(offsetof(BossPhaseState,introMode)==248)?1:-1];
typedef char BossPhaseState_effectMode_offset[(offsetof(BossPhaseState,effectMode)==252)?1:-1];
typedef char BossPhaseState_introVariant_offset[(offsetof(BossPhaseState,introVariant)==256)?1:-1];
typedef char BossPhaseState_introPercent_offset[(offsetof(BossPhaseState,introPercent)==264)?1:-1];
typedef char BossPhaseState_introOffset_offset[(offsetof(BossPhaseState,introOffset)==272)?1:-1];
typedef char BossPhaseState_introAngle_offset[(offsetof(BossPhaseState,introAngle)==280)?1:-1];
typedef char BossPhaseState_introVelocity_offset[(offsetof(BossPhaseState,introVelocity)==288)?1:-1];
typedef char BossPhaseState_introDamping_offset[(offsetof(BossPhaseState,introDamping)==296)?1:-1];
typedef char BossPhaseState_effectX_offset[(offsetof(BossPhaseState,effectX)==304)?1:-1];
typedef char BossPhaseState_effectY_offset[(offsetof(BossPhaseState,effectY)==312)?1:-1];
typedef char BossPhaseState_effectScale_offset[(offsetof(BossPhaseState,effectScale)==320)?1:-1];
typedef char BossPhaseState_effectDecay_offset[(offsetof(BossPhaseState,effectDecay)==328)?1:-1];
typedef char BossPhaseState_phaseResult_offset[(offsetof(BossPhaseState,phaseResult)==336)?1:-1];
typedef char BossPhaseState_phaseResultTimer_offset[(offsetof(BossPhaseState,phaseResultTimer)==340)?1:-1];
typedef char BossPhaseState_bonus_offset[(offsetof(BossPhaseState,bonus)==344)?1:-1];
typedef char BossPhaseState_bonusDecay_offset[(offsetof(BossPhaseState,bonusDecay)==348)?1:-1];
typedef char BossPhaseState_specialLevel_offset[(offsetof(BossPhaseState,specialLevel)==352)?1:-1];
typedef char BossPhaseState_spellRecordIndex_offset[(offsetof(BossPhaseState,spellRecordIndex)==356)?1:-1];

struct StageTitleState {
    int stageTitleActive;
    int stageTitleGraph;
    int stageTitleFrame;
    int stageTitleAlpha;
};
extern StageTitleState stageTitle;
typedef char StageTitleState_size[(sizeof(StageTitleState)==16)?1:-1];
typedef char StageTitleState_stageTitleActive_offset[(offsetof(StageTitleState,stageTitleActive)==0)?1:-1];
typedef char StageTitleState_stageTitleGraph_offset[(offsetof(StageTitleState,stageTitleGraph)==4)?1:-1];
typedef char StageTitleState_stageTitleFrame_offset[(offsetof(StageTitleState,stageTitleFrame)==8)?1:-1];
typedef char StageTitleState_stageTitleAlpha_offset[(offsetof(StageTitleState,stageTitleAlpha)==12)?1:-1];

// The common menu block has 13 identified integer roles in both layouts.
enum MenuSlot {
    MENU_TITLE,
    MENU_DIFFICULTY,
    MENU_CHARACTER,
    MENU_SHOT,
    MENU_STAGE,
    MENU_MUSIC,
    MENU_MUSIC_TOP,
    MENU_KEY_CONFIG,
    MENU_OPTION,
    MENU_CHARACTER_FLAG,
    MENU_STATE,
    MENU_TIME,
    MENU_PAUSE_SELECTION
};
extern int menuValues[16];
