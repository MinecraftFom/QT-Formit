// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>
#include <QApplication>

#include <formit.h>
#include <gui/git/login_screen.h>
#include <gui/load.h>

#define DISTRIBUTION 0

#if DISTRIBUTION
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
#else
extern "C"
{
extern void DownloadFile(const char *File);
}

int main(int Argc, char *Argv[])
{
     // Test code
     DownloadFile("https://speedtest.claranet.nl/downloadtest/bin/1GB.bin?_gl=1*x8zsyy*_ga*NzU4NDk1NS4xNzk4MTIwMjAz*_ga_JCYM2DZQPM*czE3OTgxMjAyMDEkbzEkZzAkdDE3OTgxMjA1MTkkajYwJGwwJGgw");
     return 0;
}

#endif