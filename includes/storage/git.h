// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_STORAGE_GIT
#define FORMIT_STORAGE_GIT 1
#include <git.h>

GitUserAuth *DeserializeGitUserAuth(int FD);
void         SerializeGitUserAuth  (int FD, GitUserAuth Data);

#endif