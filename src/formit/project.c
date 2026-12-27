// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>

#include <api/hash.h>
#include <project.h>
#include <string.h>

static size_t FindIndex(const ProjectDependencyManager *Manager, size_t Hash);

void InstallDependency(const ProjectDependencyManager *Manager, ProjectProfile *Profile, const ProjectDependency *Dependency)
{

}

void ExtProjectDependencyManager(ProjectDependencyManager *Manager, const ProjectDependency *Dependency)
{
    Manager->Size++;
    ProjectDependency **Deps = Manager->Dependencies;
    size_t       *IndexArray = Manager->IndexArray;

    ProjectDependency **NewDepList    = realloc(Deps, Manager->Size * sizeof(ProjectDependency *));
    size_t             *NewIndexArray = realloc(IndexArray, Manager->Size * sizeof(size_t));

    if (!NewDepList || !NewIndexArray)
    {
        Log(Manager->Logger, FATAL, "OOM: Out of memory");
        Manager->Size--;
        return;
    }

    Manager->Dependencies = NewDepList;
    Manager->IndexArray   = NewIndexArray;

    const size_t Hash  = CalculateHash(Dependency->Bin);
    const size_t Index = FindIndex(Manager, Hash);

    for (size_t I = Manager->Size; Index < I; I--)
    {
        Manager->IndexArray[I]   = Manager->IndexArray[I - 1];
        Manager->Dependencies[I] = Manager->Dependencies[I - 1];
    }

    Manager->Dependencies[Index] = (ProjectDependency *) Dependency;
    Manager->IndexArray[Index]   = Hash;
}

void ExtProjectProfile(ProjectProfile *Profile, const ProjectDependency *Dependency)
{
    Profile->Dependencies.Size++;

    ProjectDependency **Dependencies = realloc(Profile->Dependencies.Dependencies, sizeof(ProjectDependency *) * Profile->Dependencies.Size);
    if (!Dependencies)
    {
        Profile->Dependencies.Size--;
        return;
    }

    Profile->Dependencies.Dependencies                                 = Dependencies;
    Profile->Dependencies.Dependencies[Profile->Dependencies.Size - 1] = (ProjectDependency *) Dependency;
}

void FreeProject(Project *Target)
{
    FreeProjectProfile(Target->Profile);
    free(Target);
}

void FreeProjectDependency(ProjectDependency *Target)
{
    free(Target);
}

void FreeProjectDependencyManager(ProjectDependencyManager *Target)
{
    for (size_t Index = 0; Index < Target->Size; Index++)
        FreeProjectDependency(Target->Dependencies[Index]);

    FreeLogger(Target->Logger);
    free(Target->IndexArray);
    free(Target->Dependencies);
    free(Target);
}

void FreeProjectProfile(ProjectProfile *Target)
{
    for (size_t Index = 0; Index < Target->Dependencies.Size; Index++)
        FreeProjectDependency(Target->Dependencies.Dependencies[Index]);

    free(Target->Dependencies.Dependencies);
    free(Target);
}

ProjectDependency *GetDependency(const ProjectDependencyManager *Manager, const char *BinName)
{
    const size_t Hash  = CalculateHash(BinName);
    const size_t Index = FindIndex(Manager, Hash);
    ProjectDependency *Dependency = Manager->Dependencies[Index];
    if (strcmp(Dependency->Bin, BinName) != 0)
        return NULL;

    return Dependency;
}

Project *InitProject(const char *Name, const char *Path, const ProjectProfile *Profile, const GitRepoProperty *Repo)
{
    Project *Target = malloc(sizeof(Project));
    Target->Name    = Name;
    Target->Path    = Path;
    Target->Repo    = (GitRepoProperty *) Repo;
    Target->Profile = (ProjectProfile *) Profile;
    return Target;
}

ProjectDependency *InitProjectDependency(const char *BinFile, DownloadSource Source)
{
    ProjectDependency *Target = malloc(sizeof(ProjectDependency));
    Target->Bin               = BinFile;
    Target->Source            = Source;
    return Target;
}

ProjectDependencyManager *InitProjectDependencyManager()
{
    ProjectDependencyManager *Target = malloc(sizeof(ProjectDependencyManager));
    Target->Logger                   = InitLoggerDefault("Dep-Man");
    Target->Size                     = 0;
    // For further realloc

    Target->Dependencies             = malloc(sizeof(ProjectDependency));
    Target->IndexArray               = malloc(sizeof(size_t));
    return Target;
}

ProjectProfile *InitProjectProfile(const char *LaunchCli)
{
    ProjectProfile *Target            = malloc(sizeof(ProjectProfile));
    Target->LaunchCli                 = LaunchCli;
    Target->Dependencies.Size         = 0;
    Target->Dependencies.Dependencies = malloc(sizeof(ProjectDependency));
    return Target;
}

size_t FindIndex(const ProjectDependencyManager *Manager, const size_t Hash)
{
    size_t Left = 0, Right = Manager->Size, Mid;

    while (Mid = Left + (Right - Left) / 2, Left < Right)
        if (Manager->IndexArray[Mid] < Hash)
            Left = Mid + 1;
        else
            Right = Mid;

    return Left;
}