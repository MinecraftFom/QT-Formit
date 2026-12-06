// Code written by Fom477
// Copyright Fom477 2026

#include <boot.h>
#include <config.h>

// Preconfiguration
static int Preconfiguration$SetupConfigs(FormitInstance *, StagerInstance *, Stage *, Step *)
{
    SetupConfigs();
    return 0;
}

// Main
StagerInstance *InitStages()
{
    StagerInstance *Instance = Init();

    // Stages
    Instance = RegisterStage(Instance, 0, "Preconfiguration");

    // Steps
    RegisterStep(Instance, 0, 0, "Setup-Configs", Preconfiguration$SetupConfigs);

    return Instance;
}