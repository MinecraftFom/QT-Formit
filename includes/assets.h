// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_ASSETS
#define FORMIT_ASSETS 1

#include <logging.h>

#ifndef __cplusplus
typedef enum   AssetsType     AssetsType;
#endif

typedef struct Assets         Assets;
typedef struct AssetsLocation AssetsLocation;
typedef struct AssetsManager  AssetsManager;
typedef struct AssetsPiece    AssetsPiece;

enum AssetsType
{
    COLOR,
    IMAGE
};

// Pathlike object
// Path: ${Parent}/${Category}/${Child}
struct AssetsLocation
{
    const char *Parent;
    const char *Category;
    const char *Child;
};

struct AssetsManager
{
    LoggerCollection *Logger;

    size_t CollectedAssetsSize;

    size_t  *IndexArray;
    Assets **AssetSet;
};

struct AssetsPiece
{
    unsigned char *Pixels;
    int W, H, N;
};

struct Assets
{
    AssetsType     Type;
    AssetsLocation Location;
    void          *Data;
};

#ifdef __cplusplus
extern "C"
{
#endif
size_t  CalculateLocationHash(AssetsLocation Location);
size_t  FindIndex            (const AssetsManager *Manager, size_t Hash);

Assets *Get                  (const AssetsManager *Manager, AssetsLocation Location);
void    Insert               (AssetsManager *Manager, const Assets *Assets);

void    Load                 (AssetsManager *Manager);

// Initialization
AssetsManager *InitAssetsManager();

#ifdef __cplusplus
}
#endif

#endif