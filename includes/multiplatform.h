// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_MULTIPLATFORM
#define FORMIT_MULTIPLATFORM 1

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct
{
    size_t Argc;
    char  *Argv[];
} Args;

Args *AppendArg (Args *Arg, char *Argv);
Args *AppendArgs(Args *Arg, size_t Count, ...);

void FreeArgs(Args *Arg);

void OpenApplicationCall(const char *Application, Args *Arg);

#ifdef __cplusplus
}
#endif

#endif