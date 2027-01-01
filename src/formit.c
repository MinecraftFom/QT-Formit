// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>
#include <string.h>

#include <boot.h>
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
    Instance->Version      = VERSION;

    Instance->AppearanceSettings = CreateAppearanceDataDefault();
    Instance->ClientInfo         = GetGitClientInfo();
    Instance->DownloadProfile    = InitProfile(1024 * 1024, 20, 256); // Default
    Instance->GitUser            = malloc(sizeof(FormitGit)); // Left unassigned for load
    Instance->Logger             = InitLoggerDefault("Formit (Main)");
    Instance->Stager             = InitStages();
    Instance->Storage            = malloc(sizeof(FormitStorage)); // Left unassigned for load

    Log(Instance->Logger, INFO, "Booting FOrMit.");
    return Instance;
}

void FreeFormit(FormitInstance *Instance)
{
    FreeAppearanceData(Instance->AppearanceSettings);
    FreeDownloadProfile(Instance->DownloadProfile);
    free(Instance->GitUser);
    FreeLogger(Instance->Logger);
    FreeStager(Instance->Stager);
    free(Instance->Storage);
    free(Instance);
}