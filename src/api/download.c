// Code written by Fom477
// Copyright Fom477 2026

#include <errno.h>
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>
#include <unistd.h>

#include <api/socket.h>
#include <remote/download.h>

static size_t GetContentLength(const char *URL);

void FreeDownloadProfile(DownloadProfile *Profile)
{
    FreeLogger(Profile->Logger);
    free(Profile);
}

void FreeDownloadScheduler(DownloadScheduler *Scheduler)
{
    for (int Index = 0; Index < Scheduler->Total; Index++)
        FreeDownloadWorker(Scheduler->Workers[Index]);

    free(Scheduler->Workers);
    free(Scheduler->WorkerThreads);
    free(Scheduler);
}

void FreeDownloadWorker(DownloadWorker *Worker)
{
    free(Worker);
}

DownloadProfile *InitProfile(const size_t EachAllocCount, const size_t MaxRetries, const size_t MaxThreads)
{
    DownloadProfile *Profile = malloc(sizeof(DownloadProfile));
    Profile->EachAllocCount = EachAllocCount;
    Profile->MaxRetries     = MaxRetries;
    Profile->MaxThreads     = MaxThreads;
    Profile->Logger         = InitLoggerDefault("Downloader");
    return Profile;
}

DownloadScheduler *InitScheduler(DownloadProfile *Profile, const DownloadSource Source)
{
    if (!Profile || !Profile->EachAllocCount || !Profile->MaxThreads)
        return NULL; // Checks whether the profile is legal or not

    if (!Source.Idx[SYSTEM])
    {
        Log(Profile->Logger, ERROR, "File not supported on the current system");
        return NULL;
    }

    char EnterMsg[512];
    const char *URL = Source.URL[SYSTEM];
    snprintf(EnterMsg, sizeof(EnterMsg), "Downloading from link %s", URL);

    Log(Profile->Logger, INFO, EnterMsg);
    const size_t Length = GetContentLength(URL);
    if (Length == 0)
    {
        Log(Profile->Logger, ERROR, "Either invalid URL or incorrect file");
        return NULL;
    }

    size_t WorkerCount = Length / 1024 + (Length % 1024 != 0);
    WorkerCount = WorkerCount >= Profile->MaxThreads? Profile->MaxThreads: WorkerCount;

    const size_t Size = Length / WorkerCount;

    DownloadScheduler *Scheduler = malloc(sizeof(DownloadScheduler) + sizeof(char) * Length);
    Scheduler->Source             = URL;
    Scheduler->Profile            = Profile;
    Scheduler->WorkingWorkerCount = WorkerCount;
    Scheduler->Total              =  WorkerCount;
    Scheduler->Workers            = malloc(sizeof(DownloadWorker *) * WorkerCount);
    Scheduler->WorkerThreads      = malloc(sizeof(thrd_t) * WorkerCount);

    size_t From = 0;

    for (int Index = 0; Index < WorkerCount; Index++)
    {
        const size_t S = From + Size >= Length? Length - From - 1: Size;
        Scheduler->Workers[Index] = InitWorker(Scheduler, Index, From, S);
        From += S;
    }

    return Scheduler;
}

DownloadWorker *InitWorker(DownloadScheduler *Scheduler, const size_t Id, const size_t From, const size_t Size)
{
    DownloadWorker *Worker = malloc(sizeof(DownloadWorker) + sizeof(char) * Size); // Added buffer allocation
    Worker->WorkerPieceId = Id;
    Worker->Scheduler     = Scheduler;
    Worker->From          = From;
    Worker->CurrentOffset = From;
    Worker->To            = From + Size;
    Worker->Size          = Size;
    Worker->Count         = 0;
    return Worker;
}

int EnterWorkerField(void *Argv)
{
    size_t Retries = 0;
    DownloadWorker *Worker = Argv;

    const LoggerCollection *Logger = Worker->Scheduler->Profile->Logger;
    char EnterMessage[64];
    snprintf(EnterMessage, sizeof(EnterMessage), "Starting worker thread %zu", Worker->WorkerPieceId);
    Log(Logger, INFO, EnterMessage);

    const size_t EachAllocCount = Worker->Scheduler->Profile->EachAllocCount;
    const char  *URL            = Worker->Scheduler->Source;

    goto Worker;;

Retry:
    Retries++;
    if (Retries > Worker->Scheduler->Profile->MaxRetries)
    {
        Log(Logger, ERROR, "Reached max retries, stopping thread");
        while (Worker->Scheduler->WorkingWorkerCount != Worker->WorkerPieceId + 1)
            usleep(1);

        Worker->Scheduler->WorkingWorkerCount--;
        return -1;
    }

    char EnterMessage2[64];
    snprintf(EnterMessage2, sizeof(EnterMessage2), "Retry %zu on worker thread %zu", Retries, Worker->WorkerPieceId);
    Log(Logger, INFO, EnterMessage2);

Worker:
    while (Worker->Count < Worker->Size)
    {
        const size_t Start    = Worker->CurrentOffset;
        size_t End            = Start + EachAllocCount;
        End                   = End >= Worker->To? Worker->To: End;
        Worker->CurrentOffset = End;

        char Range[64];
        snprintf(Range, sizeof(Range), "Range: bytes=%zu-%zu", Start, End);
        struct curl_slist *List = NULL;
        List = curl_slist_append(List, Range);

        char *DataStream = PerformHttp(URL, List);
        if (!DataStream)
            goto Error;

        memcpy(Worker->Buffer + (Start - Worker->From), DataStream, End - Start + 1);

        Worker->Count += End - Start;
        free(DataStream);
    }

    memcpy(Worker->Scheduler->Buffer + Worker->From, Worker->Buffer, Worker->Size);
    while (Worker->Scheduler->WorkingWorkerCount != Worker->WorkerPieceId + 1)
        usleep(1);

    Worker->Scheduler->WorkingWorkerCount--;
    return 0;

Error:
    goto Retry;
}

char *StartDownloading(DownloadProfile *Profile, const DownloadSource Source)
{
    DownloadScheduler *Scheduler = InitScheduler(Profile, Source);
    if (!Scheduler)
        return NULL;

    for (int Index = 0; Index < Scheduler->Total; Index++)
    {
        thrd_t Thread;
        thrd_create(&Thread, EnterWorkerField, Scheduler->Workers[Index]);
        Scheduler->WorkerThreads[Index] = Thread;
    }

    for (int Index = 0; Index < Scheduler->Total; Index++)
        thrd_join(Scheduler->WorkerThreads[Index], NULL);

    while (Scheduler->WorkingWorkerCount > 0)
        usleep(1); // Wait until threads finished

    char *Data = strdup(Scheduler->Buffer);
    FreeDownloadScheduler(Scheduler);
    return Data;
}

size_t GetContentLength(const char *URL)
{
    CURL *Curl = Perform(URL, NULL);
    if (!Curl)
        return 0;

    curl_off_t Length = 0;

    curl_easy_getinfo(Curl, CURLINFO_CONTENT_LENGTH_DOWNLOAD_T, &Length);
    curl_easy_cleanup(Curl);
    return Length < 0? 0: Length;
}