// Code written by Fom477
// Copyright Fom477 2026 - 2027

#ifndef FORMIT_RESOURCE
#define FORMIT_RESOURCE 1

#include <zip.h>

#include <logging.h>

typedef struct ResourcePath ResourcePath;

typedef struct ResourceCategory ResourceCategory;
typedef struct ResourceLoader   ResourceLoader;
typedef struct ResourcePack     ResourcePack;

struct ResourcePath
{
    const char *Owner;
    const char *Path;
};

struct ResourceCategory
{
    const char *   TypeName;

    size_t         Count;

    size_t        *IndexHash; // Index
    ResourcePack **Pack;      // Packs
};

struct ResourceLoader
{
    LoggerCollection  *Logger;

    size_t             Count;
    size_t            *IndexHash; // Index
    ResourceCategory **Pack;      // Resource packs
};

struct ResourcePack
{
    const char  *DisplayName;
    ResourcePath Path;

    zip_t *ZipFile; // Only accepts zip files
};

#ifdef __cplusplus
extern "C"
{
#endif

size_t CalculateResourcePathHash(ResourcePath Path);

#ifdef __cplusplus
}
#endif

#endif