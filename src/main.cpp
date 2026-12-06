// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>
#include <QApplication>

#include <constant.h>
#include <git/auth.h>

#include "boot.h"
#include "gui/load.h"
#include "gui/login_window.h"
#include "gui/main_window.h"

int main(int argc, char *argv[])
{
    // Headed check
    if (argc > 1 && strcmp(argv[1], "--smoke") == 0)
    {
        printf("Headless detected, stopping program\n");
        return -1;
    }

    const GitClientInfo ClientInfo = GetGitClientInfo();
    StagerInstance *Stager = InitStages();

    FormitInstance Formit(
        APPLICATION,
        VERSION,
        CreateAppearanceData(1920, 1080, 16, "#ff0000", "#ff0000", "#ffff00", "#ffff00", "#ffffff", "#ffffff"), // Will be loaded after the first stage, defaulted to default
        ClientInfo,
        static_cast<GitUserAuth *>(malloc(sizeof(GitUserAuth))), // Will be filled after the git config load stage, if still null, then leave blank
        Stager,
        static_cast<FormitData *>(malloc(sizeof(FormitData))) // Will be filled after the load
    );

    QApplication App(argc, argv);
    Formit::Gui::Load::FormitSplashScreen Splash(&Formit);
    Splash.show();
    Splash.StartLoadInBackground();
    return QApplication::exec();
}