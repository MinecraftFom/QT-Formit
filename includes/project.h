// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_PROJECT
#define FORMIT_PROJECT 1

#include <stddef.h>

#include <git/repo.h>
#include <remote/download.h>

typedef struct Project                  Project;
typedef struct ProjectDependency        ProjectDependency;
typedef struct ProjectDependencyManager ProjectDependencyManager;
typedef struct ProjectProfile           ProjectProfile;
typedef struct ProjectSetup             ProjectSetup;

struct Project
{
    const char      *Name;
    const char      *Path;
    ProjectProfile  *Profile;
    GitRepoProperty *Repo;
};

struct ProjectDependency
{
    const char    *Bin;
    DownloadSource Source;
};

struct ProjectDependencyManager
{
    LoggerCollection   *Logger;
    size_t              Size;
    size_t             *IndexArray;
    ProjectDependency **Dependencies;
};

struct ProjectProfile
{
    const char *LaunchCli; // %s for Launch Dir

    union
    {
        size_t              Size;
        ProjectDependency **Dependencies;
    } Dependencies;
};

// Under dev
struct ProjectSetup
{

};

#ifdef __cplusplus
extern "C"
{
#endif

void CreateLocaleRepository(const char *TargetRepositoryURL);
void ImportLocaleRepository(const char *LocaleRepositoryURL);
void ImportRemoteRepository(const char *Dest, const char *RemoteRepositoryURL);

void InstallDependency     (const ProjectDependencyManager *Manager, ProjectProfile *Profile, const ProjectDependency *Dependency);

// Miscellaneous

void                      ExtProjectDependencyManager (ProjectDependencyManager *Manager, const ProjectDependency *Dependency);
void                      ExtProjectProfile           (ProjectProfile *Profile, const ProjectDependency *Dependency);
void                      FreeProject                 (Project *Target);
void                      FreeProjectDependency       (ProjectDependency *Target);
void                      FreeProjectDependencyManager(ProjectDependencyManager *Target);
void                      FreeProjectProfile          (ProjectProfile *Target);
ProjectDependency        *GetDependency               (const ProjectDependencyManager *Manager, const char *BinName);
Project                  *InitProject                 (const char *Name, const char *Path, const ProjectProfile *Profile, const GitRepoProperty *Repo);
ProjectDependency        *InitProjectDependency       (const char *BinFile, DownloadSource Source);
ProjectDependencyManager *InitProjectDependencyManager();
ProjectProfile           *InitProjectProfile          (const char *LaunchCli);

#ifdef __cplusplus
}
#endif

#endif