// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_DOWNLOAD
#define FORMIT_DOWNLOAD 1

#include <threads.h>

#include <logging.h>
#include <properties.h>

typedef struct DownloadProfile   DownloadProfile;
typedef struct DownloadScheduler DownloadScheduler;
typedef struct DownloadSource    DownloadSource;
typedef struct DownloadWorker    DownloadWorker;

struct DownloadProfile
{
    size_t EachAllocCount, MaxThreads;
    LoggerCollection *Logger;
};

struct DownloadScheduler
{
    DownloadProfile *Profile;

    const char      *Source;
    int              WorkingWorkerCount, Total;
    DownloadWorker **Workers;
    thrd_t          *WorkerThreads;
    char             Buffer[];
};

struct DownloadSource
{
    int         Idx[SUPPORTED_PLATFORM_COUNT]; // Index to check whether a specific platform is supported
    const char *URL[SUPPORTED_PLATFORM_COUNT]; // For each platform
};

struct DownloadWorker
{
    DownloadScheduler *Scheduler;
    int WorkerPieceId;
    size_t Size, Count;
    size_t From, To, CurrentOffset; // Bytes range

    char Buffer[];
};

#ifdef __cplusplus
extern "C"
{
#endif

DownloadProfile   *InitProfile  (size_t EachAllocCount, size_t MaxThreads);
DownloadScheduler *InitScheduler(DownloadProfile *Profile, const DownloadSource *Source);
DownloadWorker    *InitWorker   (DownloadScheduler *Scheduler, int Id, size_t From, size_t Size);

void FreeDownloadProfile  (DownloadProfile *Profile);
void FreeDownloadScheduler(DownloadScheduler *Scheduler);
void FreeDownloadWorker   (DownloadWorker *Worker);

int   EnterWorkerField(void *Argv);
char *StartDownloading(DownloadProfile *Profile, const DownloadSource *Source);

#ifdef __cplusplus
}
#endif

#endif