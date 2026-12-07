// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>

#include <build_check.h>
#include <curl/curl.h>
#include <git.h>
#include <string.h>
#include <git/repo.h>
#include <git/sock.h>
#include <json_object.h>
#include <json_tokener.h>
#include <../../includes/api/socket.h>

#if !BUILD_CHECK(GIT_REPO)
#   error PreprocessError: Modules not found
#endif

GitRepoProperty CreateGitRepoProperty(const char *RepoName, const char *RepoDesc, const int IsPublic)
{
    const GitRepoProperty Property = {.RepoName = RepoName, .RepoDesc = RepoDesc, .IsPublic = IsPublic};
    return Property;
}

GitRepoProperty CreateGitRepoPropertyDefault(const char *RepoName, const char *RepoDesc)
{
    return CreateGitRepoProperty(RepoName, RepoDesc, 1); // True
}

char *CreateGitRepo(const GitUserAuth UserAuth, const GitRepoProperty RepoProperty)
{
    printf("Creating repo of name %s\n", RepoProperty.RepoName);
    char Body[512];
    char Header[512];

    snprintf(Body, sizeof(Body),
        "{\"name\": \"%s\", \"description\": \"%s\", \"private\": %s}",
        RepoProperty.RepoName,
        RepoProperty.RepoDesc,
        RepoProperty.IsPublic? "true": "false");

    snprintf(Header, sizeof(Header), "Authorization: Bearer %s", UserAuth.UserToken);

    struct curl_slist *Headers = NULL;
    Headers = curl_slist_append(Headers, Header);
    Headers = curl_slist_append(Headers, "Accept: application/vnd.github+json");
    Headers = curl_slist_append(Headers, "Content-Type: application/json");
    Headers = curl_slist_append(Headers, GIT_AGENT);

    char *Raw = PerformCurl("https://api.github.com/user/repos", Headers, Body, "POST");
    if (!Raw)
    {
        fprintf(stderr, "Unable to perform curl");
        return NULL;
    }

    char *Response = strdup(Raw);
    free(Raw);

    printf("Successfully created repo: %s", Response);
    return Response;
}

static char *JsonStringDup(json_object *Object) // NULL-safe: JSON null / missing -> ""
{
    if (!Object)
        return strdup("");

    const char *String = json_object_get_string(Object);
    return strdup(String? String: "");
}

GitRepoPropertyList *GetAccessibleRepos(const GitUserAuth UserAuth) // GET /user/repos: owned + collaborator repos
{
    printf("Getting accessible repos of user %s\n", UserAuth.User.UserName);

    char Header[512];
    snprintf(Header, sizeof(Header), "Authorization: Bearer %s", UserAuth.UserToken);

    struct curl_slist *Headers = NULL;
    Headers = curl_slist_append(Headers, Header);
    Headers = curl_slist_append(Headers, "Accept: application/vnd.github+json");
    Headers = curl_slist_append(Headers, GIT_AGENT);

    char *Raw = PerformHttp("https://api.github.com/user/repos?sort=updated&per_page=100&affiliation=owner,collaborator", Headers);
    if (!Raw)
    {
        fprintf(stderr, "CurlError: Unable to perform curl\n");
        return NULL;
    }

    char *Response = strdup(Raw);
    free(Raw);

    json_object *JsonResponse = json_tokener_parse(Response);
    free(Response);

    if (!JsonResponse || json_object_get_type(JsonResponse) != json_type_array)
    {
        fprintf(stderr, "JsonError: Repos response is not an array (auth error?)\n");
        if (JsonResponse)
            json_object_put(JsonResponse);
        return NULL;
    }

    GitRepoPropertyList *List = malloc(sizeof(GitRepoPropertyList));
    List->Size = 0;

    const size_t Length = json_object_array_length(JsonResponse);
    for (size_t i = 0; i < Length; i++)
    {
        json_object *Item = json_object_array_get_idx(JsonResponse, i);

        json_object *Name = NULL, *Desc = NULL, *Priv = NULL, *Owner = NULL, *OwnerLogin = NULL;
        json_object_object_get_ex(Item, "name",         &Name);
        json_object_object_get_ex(Item, "description",  &Desc);
        json_object_object_get_ex(Item, "private",      &Priv);
        json_object_object_get_ex(Item, "owner",        &Owner);
        if (Owner)
            json_object_object_get_ex(Owner, "login", &OwnerLogin);

        if (!Name)
            continue;

        GitRepoProperty Property;
        Property.RepoName  = JsonStringDup(Name);
        Property.RepoDesc  = JsonStringDup(Desc);
        Property.IsPublic  = Priv? !json_object_get_boolean(Priv): 1;
        Property.OwnerName = JsonStringDup(OwnerLogin);

        const size_t NewSize = List->Size + 1;
        GitRepoPropertyList *Grown = realloc(List, sizeof(GitRepoPropertyList) + sizeof(GitRepoProperty) * NewSize);
        if (!Grown)
            continue;
        List = Grown;

        List->RepoProperties[List->Size] = Property;
        List->Size++;
    }

    json_object_put(JsonResponse);
    printf("Got %zu accessible repos\n", List->Size);
    return List;
}