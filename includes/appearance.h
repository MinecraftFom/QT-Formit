// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_APPEARANCE
#define FORMIT_APPEARANCE 1

typedef struct Appearance              Appearance;
typedef struct AppearanceLoadingScreen AppearanceLoadingScreen;

struct Appearance
{
    int DefaultWidth, DefaultHeight;
    int FontSize;

    AppearanceLoadingScreen *LoadingScreen; // Here uses pointer for use adjustment instead of a constant
};

struct AppearanceLoadingScreen
{
    const char *StageFontColorHex , *StepFontColorHex;
    const char *StageBarColorHex  , *StepBarColorHex;
    const char *StageBarBgColorHex, *StepBarBgColorHex;
};

#ifdef __cplusplus
extern "C" Appearance *CreateAppearanceData       (int Dw, int Dh, int Fs, const char *StageFCH, const char *StepFCH, const char *StageBCH, const char *StepBCH, const char *StageBBCH, const char *StepBBCH);
extern "C" Appearance *CreateAppearanceDataDefault();
extern "C" void        FreeAppearanceData         (Appearance *App);
#else
Appearance *CreateAppearanceData       (int Dw, int Dh, int Fs, const char *StageFCH, const char *StepFCH, const char *StageBCH, const char *StepBCH, const char *StageBBCH, const char *StepBBCH);
Appearance *CreateAppearanceDataDefault();
void        FreeAppearanceData         (Appearance *App);
#endif

#endif