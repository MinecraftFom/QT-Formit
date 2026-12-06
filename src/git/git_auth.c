// Code written by Fom477
// Copyright Fom477 2026

#include <build_check.h>
#include <git/auth.h>
#include <git/_secret.h> // Renamed by Fom477 in 5c3bd66 to avoid clashing with a local real-credentials file
#include <git/sock.h>

#if !BUILD_CHECK(GIT_AUTH)
#   error PreprocessError: Modules not found
#endif

GitUser CreateGitUser(const char *UserDisplayName, const char *UserMail, const char *UserName)
{
    const GitUser User = {.UserDisplayName = UserDisplayName, .UserMail = UserMail, .UserName = UserName};
    return User;
}

GitUserAuth CreateGitUserAuth(const GitUser User, const char *PwdToken)
{
    // The token stays owned by the caller; the struct only aliases it
    const GitUserAuth UserAuth = {.User = User, .UserToken = (char *) PwdToken};
    return UserAuth;
}

GitClientInfo GetGitClientInfo() // Suggestingly suggest to only initialize this once in your project IF you prefer neat stack space
{
    const char *DECCID = Decode(FORMIT_CLIENT_ID, FORMIT_CLIENT_ID_OFFSET_0, FORMIT_CLIENT_ID_OFFSET_1);
    const char *DECCSC = Decode(FORMIT_CLIENT_SECRET, FORMIT_CLIENT_SECRET_OFFSET_0, FORMIT_CLIENT_SECRET_OFFSET_1);

    const GitClientInfo ClientInfo = {.ClientID = DECCID, .ClientSecret = DECCSC};
    return ClientInfo;
}

GitUserAuth AuthWithToken(const char *UserToken) // Login via an existing PAT instead of the browser flow
{
    if (!UserToken || !*UserToken)
        return CreateGitUserAuth(CreateGitUser("(NULL)", "(NULL@example.com)", "(NULL)"), "gho_???");

    GitUser *User = GetUserProperty(UserToken);
    if (!User)
        return CreateGitUserAuth(CreateGitUser("(NULL)", "(NULL@example.com)", "(NULL)"), strdup(UserToken));

    const GitUserAuth UserAuth = CreateGitUserAuth(*User, strdup(UserToken));
    free(User);

    return UserAuth;
}