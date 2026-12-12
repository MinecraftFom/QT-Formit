// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_HASH
#define FORMIT_HASH 1

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif
size_t CalculateHash(const char *String);
size_t CombineHash  (size_t Hash0, size_t Hash1);
#ifdef __cplusplus
}
#endif

#endif