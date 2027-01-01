// Code written by Fom477
// Copyright Fom477 2026

#include <fcntl.h>
#include <third_party_includes/zip.h>

#include <remote/install.h>

void DownloadAndInstall(const char *RelPath, const FormitInstance *App, const DownloadSource Source)
{
    const int Fd = openat(App->Storage->StorageFD, RelPath, O_DIRECTORY | O_RDONLY | O_CREAT, 0644);
    if (Fd < 0) return;

    size_t Size = 0;
    char *Data = StartDownloading(App->DownloadProfile, Source, &Size);
    if (!Data)
    {
        close(Fd);
        return;
    }

    extract_targz_to_dirfd(Data, Size, Fd);
}
