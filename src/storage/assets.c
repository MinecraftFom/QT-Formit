// Code written by Fom477
// Copyright Fom477 2026

#include <api/hash.h>
#include <assets.h>

#include <third_party_includes/stb_image.h>

#define STB_IMAGE_IMPLEMENTATION

size_t CalculateLocationHash(const AssetsLocation Location)
{
    size_t Hash = 0;
    Hash = CombineHash(Hash, CalculateHash(Location.Parent));
    Hash = CombineHash(Hash, CalculateHash(Location.Category));
    Hash = CombineHash(Hash, CalculateHash(Location.Child));
    return Hash;
}

size_t FindIndex(const AssetsManager *Manager, const size_t Hash)
{
    size_t Left = 0, Right = Manager->CollectedAssetsSize, Mid;

    while (Mid = Left + (Right - Left) / 2, Left < Right)
        if (Manager->IndexArray[Mid] < Hash)
            Left = Mid + 1;
        else
            Right = Mid;

    return Left;
}

Assets *Get(const AssetsManager *Manager, const AssetsLocation Location)
{
    const size_t Hash  = CalculateLocationHash(Location);
    const size_t Index = FindIndex(Manager, Hash);
    Assets *Asset = Manager->AssetSet[Index];
    if (CalculateLocationHash(Asset->Location) != Hash)
        return NULL;

    return Asset;
}

void Insert(AssetsManager *Manager, const Assets *Asset)
{
    Manager->CollectedAssetsSize++;
    Assets **AssetsList = Manager->AssetSet;
    Assets **NewAssetsList = realloc(AssetsList, Manager->CollectedAssetsSize * sizeof(Assets *));

    if (!NewAssetsList)
    {
        Log(Manager->Logger, FATAL, "OOM: Out of memory");
        Manager->CollectedAssetsSize--;
        return;
    }

    const size_t Hash  = CalculateLocationHash(Asset->Location);
    const size_t Index = FindIndex(Manager, Hash);

    for (size_t I = Manager->CollectedAssetsSize; Index < I; I--)
    {
        Manager->IndexArray[I] = Manager->IndexArray[I - 1];
        Manager->AssetSet[I]   = Manager->AssetSet[I - 1];
    }

    Manager->IndexArray[Index] = Hash;
}

AssetsManager *InitAssetsManager()
{
    AssetsManager *Manager = malloc(sizeof(AssetsManager));
    Manager->CollectedAssetsSize = 0;
    Manager->IndexArray          = NULL;
    Manager->AssetSet            = NULL;
    Manager->Logger              = InitLoggerDefault("Assets-Manager");
    return Manager;
}