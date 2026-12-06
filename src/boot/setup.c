// Code written by Fom477
// Copyright Fom477 2026

#include <fcntl.h>

#include <boot.h>
#include <config.h>
#include <errno.h>
#include <formit.h>
#include <unistd.h>
#include <storage/storage.h>
#include <sys/stat.h>

// Preconfiguration
static int Preconfiguration$SetupConfigs(FormitInstance *, StagerInstance *, Stage *, Step *)
{
    SetupConfigs();
    return 0;
}

static int Preconfiguration$CreateDirectories(FormitInstance *, StagerInstance *, Stage *, Step *)
{
    if (mkdir("./avatars", 0755) == -1 && errno != EEXIST)
        return -1;

    if (mkdir("./config", 0755) == -1 && errno != EEXIST)
        return -1;

    if (mkdir("./data", 0755) == -1 && errno != EEXIST)
        return -1;

    if (mkdir("./projects", 0755) == -1 && errno != EEXIST)
        return -1;

    if (mkdir("./templates", 0755) == -1 && errno != EEXIST)
        return -1;

    return 0;
}

static int Preconfiguration$SetupDirectories(FormitInstance *Application, StagerInstance *, Stage *, Step *)
{
    // Avatar
    Application->Storage->AvatarFD = open("./avatars", O_RDONLY | O_DIRECTORY | O_CLOEXEC);

    // Config
    Application->Storage->ConfigFD = open("./config", O_RDONLY | O_DIRECTORY | O_CLOEXEC);

    // Data
    Application->Storage->StorageFD = open("./data", O_RDONLY | O_DIRECTORY | O_CLOEXEC);

    // Project
    Application->Storage->ProjectFD = open("./projects", O_RDONLY | O_DIRECTORY | O_CLOEXEC);

    // Templates
    Application->Storage->TemplateFD = open("./templates", O_RDONLY | O_DIRECTORY | O_CLOEXEC);

    return 0;
}

// Configuration
static int Configuration$ConfigAppearance(FormitInstance *Application, StagerInstance *, Stage *, Step *)
{
    const int Fd = Application->Storage->ConfigFD;
    const char *DataPath = "appearance.json";

    const int Dh = GetDataInt(PATH(DataPath), PATH("default/height"), Fd);
    const int Dw = GetDataInt(PATH(DataPath), PATH("default/width"), Fd);
    const int Fs = GetDataInt(PATH(DataPath), PATH("font/size"), Fd);

    // Hop step (?
    const char *StageFCH  = GetDataString(PATH(DataPath), PATH("loading/stage/font"), Fd);
    const char *StepFCH   = GetDataString(PATH(DataPath), PATH("loading/step/font"), Fd);
    const char *StageBCH  = GetDataString(PATH(DataPath), PATH("loading/stage/bar/front"), Fd);
    const char *StepBCH   = GetDataString(PATH(DataPath), PATH("loading/step/bar/front"), Fd);
    const char *StageBBCH = GetDataString(PATH(DataPath), PATH("loading/stage/bar/back"), Fd);
    const char *StepBBCH  = GetDataString(PATH(DataPath), PATH("loading/step/bar/back"), Fd);

    Application->AppearanceSettings->DefaultHeight = Dh <= 0? 1080: Dh;
    Application->AppearanceSettings->DefaultWidth  = Dw <= 0? 1920: Dw;
    Application->AppearanceSettings->FontSize      = Fs <= 0? 16:   Fs;

    Application->AppearanceSettings->LoadingScreen->StageFontColorHex  = StageFCH?  StageFCH  : "#ff00ff";
    Application->AppearanceSettings->LoadingScreen->StepFontColorHex   = StepFCH?   StepFCH   : "#ff00ff";
    Application->AppearanceSettings->LoadingScreen->StageBarColorHex   = StageBCH?  StageBCH  : "#00ffff";
    Application->AppearanceSettings->LoadingScreen->StepBarColorHex    = StepBCH?   StepBCH   : "#00ffff";
    Application->AppearanceSettings->LoadingScreen->StageBarBgColorHex = StageBBCH? StageBBCH : "#ffffff";
    Application->AppearanceSettings->LoadingScreen->StepBarBgColorHex  = StepBBCH?  StepBBCH  : "#ffffff";

    return 0;
}

// Final cleanup
// TODO: Debug function marked for removal
static int FinalCleanup$MessUp(FormitInstance *, StagerInstance *, Stage *, Step *)
{
    sleep(2);
}

// Main
StagerInstance *InitStages()
{
    StagerInstance *Instance = Init();

    // Stages
    Instance = RegisterStage(Instance, 0, "Preconfiguration");
    Instance = RegisterStage(Instance, 1, "Configuration");
    Instance = RegisterStage(Instance, 2, "Final-Cleanup");

    // Steps
    {
        RegisterStep(Instance, 0, 0, "Setup-Configs", Preconfiguration$SetupConfigs);
        RegisterStep(Instance, 0, 1, "Setup-Create-Directories", Preconfiguration$CreateDirectories);
        RegisterStep(Instance, 0, 2, "Setup-Directories", Preconfiguration$SetupDirectories);
        RegisterStep(Instance, 0, 3, "Setup-Mess-Up", FinalCleanup$MessUp);
    }

    {
        RegisterStep(Instance, 1, 0, "Config-Appearance", Configuration$ConfigAppearance);
        RegisterStep(Instance, 1, 1, "Config-Mess-Up", FinalCleanup$MessUp);
    }

    {
        // TODO: Debug code, remove
        RegisterStep(Instance, 2, 0, "Mess-Up", FinalCleanup$MessUp);
    }

    return Instance;
}