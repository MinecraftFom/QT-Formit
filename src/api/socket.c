// Code written by Fom477
// Copyright Fom477 2026

#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <api/socket.h>
#include <multiplatform.h>
#include <properties.h>

char *PerformHttp(const char *Url, struct curl_slist *Header)
{
    char *Error;
    CURL *Curl = curl_easy_init();
    if (!Curl)
    {
        Error = "CurlError: Unable to init curl";
        goto OnError;
    }

    CurlMemoryStruct Mem;
    Mem.Memory = malloc(1);
    Mem.Size   = 0;

    if (!Mem.Memory)
    {
        Error = "OOM: No enough memory to alloc";
        goto OnError;
    }

    curl_easy_setopt(Curl, CURLOPT_URL,            Url);

    curl_easy_setopt(Curl, CURLOPT_NOBODY,         1L);
    curl_easy_setopt(Curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(Curl, CURLOPT_HTTPGET,        1L);
    curl_easy_setopt(Curl, CURLOPT_WRITEFUNCTION,  WriteCallback);
    curl_easy_setopt(Curl, CURLOPT_WRITEDATA,      (void *)&Mem);

    if (Header)
        curl_easy_setopt(Curl, CURLOPT_HTTPHEADER, Header);

    const CURLcode Res = curl_easy_perform(Curl);
    if (Header)
        curl_slist_free_all(Header);
    curl_easy_cleanup(Curl);

    if (Res != CURLE_OK)
    {
        perror("CurlError");
        fprintf(stderr, "Curl failed with code %d\n", Res);
        Error = "CurlError: Unable to perform curl";
        free(Mem.Memory);
        goto OnError;
    }

    printf("Got response data: %s\n", Mem.Memory);
    return Mem.Memory;
OnError:
    if (!Error)
        Error = "NULL Specified";

    fprintf(stderr, "%s\n", Error);
    return NULL;
}

char *PerformCurl(const char *Url, struct curl_slist *Header, char *Body, const char *Method)
{
    char *Error;
    CURL *Curl = curl_easy_init();
    if (!Curl)
    {
        Error = "CurlError: Unable to init curl";
        goto OnError;
    }

    CurlMemoryStruct Mem;
    Mem.Memory = malloc(1);
    Mem.Size   = 0;

    if (!Mem.Memory)
    {
        Error = "OOM: No enough memory to alloc";
        goto OnError;
    }

    curl_easy_setopt(Curl, CURLOPT_URL,            Url);

    curl_easy_setopt(Curl, CURLOPT_CUSTOMREQUEST,  Method);
    curl_easy_setopt(Curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(Curl, CURLOPT_HTTPHEADER,     Header);
    curl_easy_setopt(Curl, CURLOPT_POSTFIELDS,     Body);
    curl_easy_setopt(Curl, CURLOPT_WRITEFUNCTION,  WriteCallback);
    curl_easy_setopt(Curl, CURLOPT_WRITEDATA,      (void *)&Mem);

    const CURLcode Res = curl_easy_perform(Curl);
    curl_slist_free_all(Header);
    curl_easy_cleanup(Curl);

    if (Res != CURLE_OK)
    {
        perror("CurlError");
        fprintf(stderr, "Curl failed with code %d\n", Res);
        Error = "CurlError: Unable to perform curl";
        free(Mem.Memory);
        goto OnError;
    }

    printf("Got response data: %s\n", Mem.Memory);
    return Mem.Memory;
OnError:
    if (!Error)
        Error = "NULL Specified";

    fprintf(stderr, "%s\n", Error);
    return NULL;
}

CURL *Perform(const char *Url, struct curl_slist *Header)
{
    char *Error;
    CURL *Curl = curl_easy_init();
    if (!Curl)
    {
        Error = "CurlError: Unable to init curl";
        goto OnError;
    }

    CurlMemoryStruct Mem;
    Mem.Memory = malloc(1);
    Mem.Size   = 0;

    if (!Mem.Memory)
    {
        Error = "OOM: No enough memory to alloc";
        goto OnError;
    }

    curl_easy_setopt(Curl, CURLOPT_URL,            Url);

    curl_easy_setopt(Curl, CURLOPT_NOBODY,         1L);
    curl_easy_setopt(Curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(Curl, CURLOPT_WRITEFUNCTION,  WriteCallback);
    curl_easy_setopt(Curl, CURLOPT_WRITEDATA,      (void *)&Mem);
    curl_easy_setopt(Curl, CURLOPT_VERBOSE,        1L);
    curl_easy_setopt(Curl, CURLOPT_IPRESOLVE,      CURL_IPRESOLVE_V4);
    curl_easy_setopt(Curl, CURLOPT_HTTP_VERSION,   CURL_HTTP_VERSION_1_1);

    if (Header)
        curl_easy_setopt(Curl, CURLOPT_HTTPHEADER, Header);

    const CURLcode Res = curl_easy_perform(Curl);

    if (Res != CURLE_OK)
    {
        perror("CurlError");
        fprintf(stderr, "Curl failed with code %d\n", Res);
        Error = "CurlError: Unable to perform curl";
        free(Mem.Memory);
        goto OnError;
    }

    free(Mem.Memory);

    return Curl;

    OnError:
        if (!Error)
            Error = "NULL Specified";

    fprintf(stderr, "%s\n", Error);
    if (Curl)
        curl_easy_cleanup(Curl);
    return NULL;
}

size_t WriteCallback(const void *Content, const size_t Size, const size_t N, void *Mem)
{
    const size_t      ActualSize = Size * N;
    CurlMemoryStruct *Memory     = Mem; // Cast to something we can process

    char *CPtr = realloc(Memory->Memory, Memory->Size + ActualSize + 1);
    if (!CPtr)
        return -1; // ... *OOM

    Memory->Memory = CPtr;
    memcpy(&Memory->Memory[Memory->Size], Content, ActualSize);
    Memory->Size += ActualSize;
    Memory->Memory[Memory->Size] = '\0';
    return ActualSize;
}


inline void StartBrowser(const char *Url)
{
    printf("Starting browser of link %s\n", Url);
    Args *Arg = NULL;

    switch (SYSTEM)
    {
        case LINUX:
        {
            Arg = AppendArg(Arg, (char *) Url);
            OpenApplicationCall("xdg-open", Arg);
        }
        case MACOS:
        {
            Arg = AppendArg(Arg, (char *) Url);
            OpenApplicationCall("open", Arg);
        }
        case WINDOWS:
        {
            char Link[512];
            snprintf(Link, sizeof(Link), "[%s](%s)", Url, Url);
            Arg = AppendArgs(Arg, 2, "", Link);
            OpenApplicationCall("start", Arg);
        }
        default:
            fprintf(stderr, "Current platform is not supported by Formit, please report this to the contributors or the author\n");
    }

    FreeArgs(Arg);
}