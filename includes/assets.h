// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_ASSETS
#define FORMIT_ASSETS 1

#define STB_IMAGE_IMPLEMENTATION

#include <logging.h>
#include <third_party_includes/stb_image.h>

typedef struct Assets         Assets;
typedef enum   AssetsType     AssetsType;
typedef struct AssetsLocation AssetsLocation;
typedef struct AssetsManager  AssetsManager;
typedef struct AssetsPiece    AssetsPiece;

enum AssetsType
{
    COLOR,
    IMAGE,
    VIDEO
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
    Assets **Assets;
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

size_t CalculateLocationHash(AssetsLocation Location);
size_t FindIndex            (const AssetsManager *Manager, size_t Hash);

Assets *Get                  (const AssetsManager *Manager, AssetsLocation Location);
void    Insert               (AssetsManager *Manager, const Assets *Assets);

#endif