// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_PROJECT
#define FORMIT_PROJECT 1

#include <stddef.h>

#include <git/repo.h>

#include "remote/download.h"

typedef struct Project                  Project;
typedef struct ProjectDependency        ProjectDependency;
typedef struct ProjectDependencyManager ProjectDependencyManager;
typedef struct ProjectProfile           ProjectProfile;
typedef struct ProjectSetup             ProjectSetup;

struct Project
{
    const char      *Name;
    const char      *Path;
    GitRepoProperty *Repo;
};

struct ProjectDependency
{
    const char *Id;
    const char *DownloadUrl;
};

struct ProjectDependencyManager
{
    size_t              Size;
    size_t             *IndexArray;
    ProjectDependency **Dependencies;
};

struct ProjectIDE
{
    const char *Name;
    const char *BinPath;
    const char *Cli;
    const char *DownloadUrl;
};

struct ProjectProfile
{
    union
    {
        size_t              Count;
        ProjectDependency **Dependencies;
    } Dependencies;

    union
    {
        const char     *Name;
        const char     *BinaryFile;
        const char     *Cli;
        DownloadSource *Source;
    } IDE;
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

#ifdef __cplusplus
}
#endif

#endif