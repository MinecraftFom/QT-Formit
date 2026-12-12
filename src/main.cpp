// Code written by Fom477
// Copyright Fom477 2026

#include <cstdio>
#include <cstring>
#include <QApplication>

#include <formit.h>

int main(const int Argc, char *Argv[])
{
    // Headed check
    if (HeadedCheck(Argc, Argv))
    {
        printf("Headless detected, stopping program\n");
        return -1;
    }

    // Hello, nice to meet you
    FormitInstance *Formit = InitInstance();

    // Back to the beginning
    FreeFormit(Formit);
    return 0;
}