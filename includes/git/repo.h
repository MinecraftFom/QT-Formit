// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_GIT_REPO
#define FORMIT_GIT_REPO 1

typedef struct GitRepoProperty     GitRepoProperty;
typedef struct GitRepoPropertyList GitRepoPropertyList;

struct GitRepoProperty
{
    const char *RepoName;
    const char *RepoDesc;
    int         IsPublic; // Defaulted to true

    const char *OwnerName; // Set by GetAccessibleRepos(); NULL for locally-built properties
};

struct GitRepoPropertyList
{
    size_t          Size;
    GitRepoProperty RepoProperties[];
};

#ifdef __cplusplus
extern "C" GitRepoProperty CreateGitRepoProperty       (const char *RepoName, const char *RepoDesc, int isPublic);
extern "C" GitRepoProperty CreateGitRepoPropertyDefault(const char *RepoName, const char *RepoDesc);

extern "C" char           *CreateGitRepo               (GitUserAuth UserAuth, GitRepoProperty RepoProperty);
extern "C" GitRepoPropertyList *GetAccessibleRepos     (GitUserAuth UserAuth); // Repos the account owns or can access
// extern "C" GitRepoPropertyList *ExtendList(GitRepoPropertyList *List, GitRepoProperty Repo);
#else
GitRepoProperty CreateGitRepoProperty       (const char *RepoName, const char *RepoDesc, int IsPublic);
GitRepoProperty CreateGitRepoPropertyDefault(const char *RepoName, const char *RepoDesc);

char           *CreateGitRepo               (GitUserAuth UserAuth, GitRepoProperty RepoProperty);
GitRepoPropertyList *GetAccessibleRepos     (GitUserAuth UserAuth);
// TODO: Add repo modification & deletion stuff
#endif
#endif