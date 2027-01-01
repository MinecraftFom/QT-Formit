// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_MAIN
#define FORMIT_MAIN 1

#include <appearance.h>
#include <data.h>
#include <git.h>
#include <logging.h>
#include <remote/download.h>
#include <stage.h>

typedef struct FormitInstance FormitInstance; // Added keyword 'struct' for c capability

typedef Appearance       FormitAppearance;
typedef GitClientInfo    FormitClient;
typedef DownloadProfile  FormitDownloader;
typedef GitUserAuth      FormitGit;
typedef LoggerCollection FormitLogger;
typedef StagerInstance   FormitStager;
typedef FormitData       FormitStorage;

struct FormitInstance
{
    const char       *InstanceName;
    const char       *Version;

    FormitAppearance *AppearanceSettings;
    FormitClient      ClientInfo;
    FormitDownloader *DownloadProfile;
    FormitGit        *GitUser;
    FormitLogger     *Logger;
    FormitStager     *Stager;
    FormitStorage    *Storage;
};

#ifdef __cplusplus
extern "C"
{
#endif
int             HeadedCheck(int Argc, char *Argv[]);
FormitInstance *InitInstance();
void            FreeFormit(FormitInstance *Instance);
#ifdef __cplusplus
}
#endif

#endif