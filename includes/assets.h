// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_ASSETS
#define FORMIT_ASSETS 1

#define STB_IMAGE_IMPLEMENTATION

// Never suppose anyone to understand
// what in world is this declaration doing
#define GET_FROM_MAP(MAP, KEY) ((unsigned long long) KEY)[MAP->MemoryLayout]
#define GET_VALUE(KEY) *((AssetsPiece*) ((unsigned long long) KEY))

#include <third_party_includes/stb_image.h>

typedef struct AssetsLocation AssetsLocation;
typedef struct AssetsManager  AssetsManager;
typedef struct AssetsPiece    AssetsPiece;

// Pathlike object
// Path: ${Parent}/${Category}/${Child}
struct AssetsLocation
{
    const char *Parent;
    const char *Category;
    const char *Child;
};

// A fast way to get the
// object if we have the
// memory address:
// *(MemoryLayout + *Key)
// which is equivalent to
// MemoryLayout[*Key]
// also equivalent to
// *Key[MemoryLayout]
struct AssetsManager
{
    size_t CollectedAssetsSize;

    int *Index;
    AssetsLocation **MemoryLayout;
};

struct AssetsPiece
{
    unsigned char *Pixels;
    int W, H, N;
};

size_t CalculateLocationHash(AssetsLocation Location);

#endif