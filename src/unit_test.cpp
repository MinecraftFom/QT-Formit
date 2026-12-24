// Code written by Fom477
// Copyright Fom477 2026

// The unit test is only based on linux environment

#include <cstdio>
#include <cstdlib>

#include <remote/download.h>

extern "C"
{
void DownloadFile(const char *File)
{
    DownloadProfile *Profile = InitProfile(256, 20, 1024);

    const DownloadSource Source = {
        .Idx = {
            0,
            0,
            0,
            1,
            0,
            0,
            0
        },
        .URL = {
            "",
            "",
            "",
            File,
            "",
            "",
            ""
        }
    };

    char *Data = StartDownloading(Profile, Source);
    fprintf(stdout, "Recv data: \n%s", Data);
    free(Data);

    FreeDownloadProfile(Profile);
}
}