// Code written by Fom477
// Copyright Fom477 2026 - 2027

#include <stdlib.h>

#include <api/hash.h>
#include <resource.h>

size_t CalculateResourcePathHash(ResourcePath Path)
{
    size_t Hash = 0;
    Hash = CombineHash(Hash, CalculateHash(Path.Owner));
    Hash = CombineHash(Hash, CalculateHash(Path.Path));
    return Hash;
}

ResourcePack *CreateResourcePack(ResourcePath Path, const char *DisplayName, const zip_t *ZipFile)
{
    ResourcePack *Pack = malloc(sizeof(ResourcePack));
    Pack->DisplayName = DisplayName;
    Pack->Path        = Path;
    Pack->ZipFile     = (zip_t *) ZipFile;

    return Pack;
}

ResourceCategory *InitResourceCategory(const char *TypeName)
{
    ResourceCategory *Category = malloc(sizeof(ResourceCategory));
    Category->Count    = 0;
    Category->TypeName = TypeName;

    Category->IndexHash = malloc(sizeof(size_t));
    Category->Pack      = malloc(sizeof(ResourcePack));
    return Category;
}

ResourceLoader *InitResourceLoader()
{
    ResourceLoader *Loader = malloc(sizeof(ResourceLoader));
    Loader->Count  = 0;
    Loader->Logger = InitLoggerDefault("Resource-Loader");

    Loader->IndexHash  = malloc(sizeof(size_t));
    Loader->Categories = malloc(sizeof(ResourceCategory));
    return Loader;
}

void FreeResourcePack(ResourcePack *Pack)
{
    zip_close(Pack->ZipFile);
    free(Pack);
}

void FreeResourceCategory(ResourceCategory *Category)
{
    for (size_t Index = 0; Index < Category->Count; Index++)
        free(Category->Pack[Index]);

    free(Category->IndexHash);
    free(Category->Pack);
    free(Category);
}

void FreeResourceLoader(ResourceLoader *Loader)
{
    for (size_t Index = 0; Index < Loader->Count; Index++)
        free(Loader->Categories[Index]);

    FreeLogger(Loader->Logger);

    free(Loader->Categories);
    free(Loader->IndexHash);
    free(Loader);
}