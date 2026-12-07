// Code written by Fom477
// Copyright Fom477 2026

#include <appearance.h>
#include <stdlib.h>

Appearance *CreateAppearanceData(const int Dw, const int Dh, const int Fs, const char *StageFCH, const char *StepFCH, const char *StageBCH, const char *StepBCH, const char *StageBBCH, const char *StepBBCH)
{
    Appearance *App              = (Appearance *) malloc(sizeof(Appearance));
    AppearanceLoadingScreen *Als = (AppearanceLoadingScreen *) malloc(sizeof(AppearanceLoadingScreen));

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