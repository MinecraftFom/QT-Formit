// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>
#include <QApplication>

#include <formit.h>
#include <gui/git/login_screen.h>
#include <gui/load.h>

int main(int Argc, char *Argv[])
{
    // Headed check
    if (HeadedCheck(Argc, Argv))
    {
        printf("Headless detected, stopping program\n");
        return -1;
    }

    QApplication Application(Argc, Argv);

    // Hello, nice to meet you
    FormitInstance *Formit = InitInstance();

    Formit::Gui::Load::FormitSplashScreen FormitSplash(Formit);
    FormitSplash.show();
    FormitSplash.StartLoadInBackground();

    Formit::Gui::Git::LoginScreen::FormitLoginScreen LoginScreen(Formit);
    LoginScreen.show();

    const int Result = QApplication::exec();

    // Back to the beginning
    FreeFormit(Formit);
    return Result;
}