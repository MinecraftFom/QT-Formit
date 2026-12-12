// Code written by Fom477
// Copyright Fom477 2026

#include <appearance.h>
#include <stdlib.h>

Appearance *CreateAppearanceData(const int Dw, const int Dh, const int Fs, const char *StageFCH, const char *StepFCH, const char *StageBCH, const char *StepBCH, const char *StageBBCH, const char *StepBBCH)
{
    Appearance *App              = malloc(sizeof(Appearance));
    AppearanceLoadingScreen *Als = malloc(sizeof(AppearanceLoadingScreen));

    Als->StageFontColorHex  = StageFCH;
    Als->StepFontColorHex   = StepFCH;
    Als->StageBarColorHex   = StageBCH;
    Als->StepBarColorHex    = StepBCH;
    Als->StageBarBgColorHex = StageBBCH;
    Als->StepBarBgColorHex  = StepBBCH;

    App->DefaultHeight = Dh;
    App->DefaultWidth  = Dw;
    App->FontSize      = Fs;
    App->LoadingScreen = Als;

    return App;
}

Appearance *CreateAppearanceDataDefault()
{
    return CreateAppearanceData(1920, 1080, 16, "#000000", "#000000", "#ff0000", "#ff0000", "#ffffff", "#ffffff");
}

void FreeAppearanceData(Appearance *App)
{
    free(App->LoadingScreen);
    free(App);
}