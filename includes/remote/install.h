// Code written by Fom477
// Copyright Fom477 2026 - 2027

#ifndef FORMIT_INSTALL
#define FORMIT_INSTALL 1

#include <formit.h>
#include <remote/download.h>

#ifdef __cplusplus
extern "C"
{
#endif

void DownloadAndInstall(const char *RelPath, const FormitInstance *App, DownloadSource Source);

#ifdef __cplusplus
}
#endif

#endif