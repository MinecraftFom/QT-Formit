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

#endif