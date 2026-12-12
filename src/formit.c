// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>
#include <string.h>

#include <constant.h>
#include <formit.h>
#include <git/auth.h>

int HeadedCheck(const int Argc, char *Argv[])
{
    return Argc > 1 && strcmp(Argv[1], "--smoke") == 0;
}

FormitInstance *InitInstance()
{
    FormitInstance *Instance = malloc(sizeof(FormitInstance));
    Instance->InstanceName = APPLICATION;
    Instance->Version      = APPLICATION;

    Instance->AppearanceSettings = malloc(sizeof(FormitAppearance)); // Left unassigned for load
    Instance->ClientInfo         = GetGitClientInfo();
    Instance->GitUser            = malloc(sizeof(FormitGit)); // Left unassigned for load
    Instance->Logger             = InitLoggerDefault("Formit (Main)");
    Instance->Stager             = InitStager();
    Instance->Storage            = malloc(sizeof(FormitStorage)); // Left unassigned for load

    Instance->AppearanceSettings->LoadingScreen = malloc(sizeof(AppearanceLoadingScreen));

    return Instance;
}

void FreeFormit(FormitInstance *Instance)
{
    FreeAppearanceData(Instance->AppearanceSettings);
    free(Instance->GitUser);
    FreeLogger(Instance->Logger);
    FreeStager(Instance->Stager);
    free(Instance->Storage);
    free(Instance);
}