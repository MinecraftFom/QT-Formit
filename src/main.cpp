// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>

#include <QApplication>

#include <config.h>
#include "gui/login_window.h"
#include "gui/main_window.h"

int main(int argc, char *argv[])
{
    QApplication App(argc, argv);
    SetupConfigs();

    // CI / headless check: verify the Qt platform loads and all GUI modules link
    if (argc > 1 && strcmp(argv[1], "--smoke") == 0)
    {
        printf("Smoke test: Qt platform up, GUI modules linked.\n");
        return 0;
    }

    Formit::QtUi::LoginWindow Login;
    if (Login.exec() != QDialog::Accepted)
        return 0;

    Formit::QtUi::MainWindow Main(Login.GetAuth());
    Main.show();

    return App.exec();
}
