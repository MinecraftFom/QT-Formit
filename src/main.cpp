// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>

#include <QApplication>

#include <config.h>

#include "gui/load.h"
#include "gui/login_window.h"
#include "gui/main_window.h"

int main(int argc, char *argv[])
{
    QApplication App(argc, argv);
    SetupConfigs();

    // CI / headless check: verify the Qt platform loads and all GUI modules
    // link. Must exit BEFORE the boot sequence, otherwise the smoke test
    // never returns and CI times out.
    if (argc > 1 && strcmp(argv[1], "--smoke") == 0)
    {
        printf("Smoke test: Qt platform up, GUI modules linked.\n");
        return 0;
    }

    // NOTE: the login -> main window flow is temporarily commented out while
    // the splash screen boot sequence is under construction (Fom477).
    // Formit::QtUi::LoginWindow Login;
    // if (Login.exec() != QDialog::Accepted)
    //     return 0;
    // Formit::QtUi::MainWindow Main(Login.GetAuth());
    // Main.show();
    StagerInstance *Stager = Init();
    Stager = RegisterStage(Stager, 0, "Fom477 test");
    Stager = RegisterStage(Stager, 1, "Nyangirl test");

    for (int j = 0; j < 255; j++)
        RegisterStep(Stager, 0, j, "awa_", [](auto p0, auto p1, auto p2) -> int {
        // Pretend to be a mojangic (super slow) task
        for (int i = 0; i < 10; i++)
        {
            printf("Neko\n");
        }
        usleep(100000);
        return 0;
    });

    for (int j = 0; j < 255; j++)
    RegisterStep(Stager, 1, j, "Nyan", [](auto p0, auto p1, auto p2) -> int {
        // Pretend to be a maga-mojanic (super maga slow) task
        for (int i = 0; i < 20; i++)
        {
            printf("Nyan");
            // sleep(1);
        }
        usleep(50000);
        return 0;
    });

    printf("Stager size: %d\n", Stager->StageCount);
    printf("Stager step size at 0: %d\nStager step size at 1: %d", Stager->Stages[0]->StepCount, Stager->Stages[1]->StepCount);

    Appearance *Appear = CreateAppearanceData(1920, 1080, 16, "#ff0000", "#ff0000", "#00ff00", "#00ff00", "#0000ff", "#0000ff");
    // Brace aggregate initialization: the parenthesized form (P0960) is not
    // supported by the NDK's clang, which broke the android build
    FormitInstance Instance{"Formit", "0.0.1", Appear, GitClientInfo{NULL, NULL}, NULL, Stager, FormitData{0, 0, 0, 0, 0}};
    Formit::Gui::Load::FormitSplashScreen FormitApp(&Instance);

    FormitApp.show();
    FormitApp.StartLoadInBackground();
    return App.exec();

    // return 0;
}