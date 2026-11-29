// Code written by Fom477
// Copyright Fom477 2026

#include <stdlib.h>
#include <string.h>
#include <storage/git.h>
#include <storage/storage.h>

GitUserAuth *DeserializeGitUserAuth(const int FD)
{
    const char *DisplayName = GetDataString(PATH("github/user.json"), PATH("auth/display_name"), FD);
    const char *Mail        = GetDataString(PATH("github/user.json"), PATH("auth/mail"), FD);
    const char *Name        = GetDataString(PATH("github/user.json"), PATH("auth/name"), FD);
    const char *Token       = GetDataString(PATH("github/user.json"), PATH("auth/token"), FD);

    if (!DisplayName || !Mail || !Name || !Token)
        return NULL; // The file isn't existing or not complete

    GitUserAuth *Data          = malloc(sizeof(GitUserAuth));
    Data->UserToken            = strdup(Token);
    Data->User.UserDisplayName = strdup(DisplayName);
    Data->User.UserMail        = strdup(Mail);
    Data->User.UserName        = strdup(Name);
    return Data;
}

void SerializeGitUserAuth(const int FD, const GitUserAuth Data)
{
    StoreDataString(PATH("github/user.json"), PATH("auth/display_name"), FD, Data.User.UserDisplayName);
    StoreDataString(PATH("github/user.json"), PATH("auth/mail"), FD, Data.User.UserDisplayName);
    StoreDataString(PATH("github/user.json"), PATH("auth/name"), FD, Data.User.UserDisplayName);
    StoreDataString(PATH("github/user.json"), PATH("auth/token"), FD, Data.UserToken);
}