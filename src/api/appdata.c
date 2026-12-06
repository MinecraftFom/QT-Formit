// Code written by Fom477
// Copyright Fom477 2026

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include <api/appdata.h>

#define APP_DATA_DIR_NAME ".formit"

int OpenAppDataDir(void)
{
    const char *Home = getenv("HOME");
    if (!Home || Home[0] == '\0')
        return -1;

    char Path[512];
    snprintf(Path, sizeof(Path), "%s/" APP_DATA_DIR_NAME, Home);

    if (mkdir(Path, 0700) == -1 && errno != EEXIST)
        return -1;

    const int FD = open(Path, O_RDONLY | O_DIRECTORY);
    if (FD == -1)
        return -1;

    fchmod(FD, 0700); // Best effort: keep the data directory private

    return FD;
}

void CloseAppDataDir(const int FD)
{
    if (FD != -1)
        close(FD);
}

int RemoveStoredAuth(void)
{
    const int DirFD = OpenAppDataDir();
    if (DirFD == -1)
        return -1;

    int Result = -1;

    const int SubFD = openat(DirFD, "github", O_RDONLY | O_DIRECTORY);
    if (SubFD != -1)
    {
        Result = unlinkat(SubFD, "user.json", 0);
        close(SubFD);
    }

    CloseAppDataDir(DirFD);
    return Result; // -1 also when nothing was stored yet
}
