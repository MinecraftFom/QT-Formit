// Code written by Fom477
// Copyright Fom477 2026

#include <stdio.h>
#include <stdlib.h>

#include <multiplatform.h>
#include <properties.h>
#include <string.h>

#if SYSTEM == ANDROID
// No external includes required
#elif SYSTEM == APPPLR
// No external includes required
#elif SYSTEM == IPHONE
// No external includes required
#elif SYSTEM == LINUX
#include <sys/types.h>
#include <unistd.h>
#elif SYSTEM == MACOS
#include <spawn.h>
#include <unistd.h>
extern char **environ;
#elif SYSTEM == WINDOWS
#include <windows.h>
#endif

Args *AppendArg(Args *Arg, char *Argv)
{
    if (!Arg)
    {
        Arg = malloc(sizeof(Args) + sizeof(char *));
        Arg->Argc    = 0;
        Arg->Argv[0] = NULL;
    }

    if (!Argv)
        return Arg;

    Arg->Argc++;
    Args *Arg2 = realloc(Arg, sizeof(Args) + (Arg->Argc + 1) * sizeof(char *));
    if (!Arg2)
    {
        Arg->Argc--;
        return Arg;
    }

    Arg2->Argv[Arg2->Argc - 1] = strdup(Argv);
    Arg2->Argv[Arg2->Argc]     = NULL; // End of argv
    return Arg2;
}

Args *AppendArgs(Args *Arg, const size_t Count, ...)
{
    void *MemOffset = (void *) &Count;

    for (size_t Index = 0; Index < Count; Index++)
    {
        constexpr size_t Each = sizeof(char *);
        char *CVArg = MemOffset + Each * (Index + 1); // Current virtual argument
        Arg = AppendArg(Arg, CVArg);
    }

    return Arg;
}

void FreeArgs(Args *Arg)
{
    for (size_t Index = 0; Index < Arg->Argc; Index++)
        free(Arg->Argv[Index]);

    free(Arg->Argv);
}

void OpenApplicationCall(const char *ApplicationName, Args *Arg) // WARNING: The Arg object won't be free-ed!
{
    Args *Argv = NULL;
    AppendArg(Argv, (char *) ApplicationName);
    for (size_t Index = 0; Index < Arg->Argc; Index++)
        AppendArg(Argv, Arg->Argv[Index]);

#if SYSTEM == ANDROID
    fprintf(stderr, "Platform 'Android' not supported\n");
#elif SYSTEM == APPLE
    fprintf(stderr, "Platform 'Apple (unrecognized)' not supported\n");
#elif SYSTEM == IPHONE
    fprintf(stderr, "Platform 'IPhone' not supported\n");
#elif SYSTEM == LINUX
    pid_t Pid = fork();
    if (Pid < 0)
        return;

    if (Pid == 0)
    {
        execvp(ApplicationName, Argv->Argv);
        _exit(127);
    }
#elif SYSTEM == MACOS
    pid_t Pid;
    posix_spawn(&Pid, ApplicationName, NULL, NULL, Argv->Argv, environ)
#elif SYSTEM == WINDOWS
    STARTUPINFOA StartupInfo        = { sizeof(si) };
    PROCESS_INFORMATION ProcessInfo = { 0 };

    if (!CreateProcessA(
            ApplicationName,
            Argv->Argv,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &StartupInfo,
            &ProcessInfo))
    {
        return;
    }

    CloseHandle(ProcessInfo.hProcess);
    CloseHandle(ProcessInfo.hThread);
#else
    fprintf(stderr, "Current system unsupported\n");
#endif

    FreeArgs(Argv);
}