// Code written by Fom477
// Copyright Fom477 2026 - 2027

#ifndef FORMIT_RESOURCE
#define FORMIT_RESOURCE 1

#include <zip.h>

#include <logging.h>

typedef struct ResourcePath ResourcePath;

typedef struct ResourceCategory  ResourceCategory;
typedef struct ResourceLoader    ResourceLoader;

typedef struct ResourceDirectory ResourceDirectory;
typedef struct ResourcePack      ResourcePack;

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
    ResourceCategory **Categories;
};

struct ResourceDirectory
{
    size_t SubFiles;
    char **FilePath;
};

struct ResourcePack
{
    const char *DisplayName;
    const char *Name;

    zip_t *ZipFile; // Only accepts zip files
};

#ifdef __cplusplus
extern "C"
{
#endif

size_t CalculateResourcePathHash(ResourcePath Path);

ResourceDirectory *CreateResourceDirectory();
ResourcePack      *CreateResourcePack     (const char *Name, const char *DisplayName, const zip_t *ZipFile);

ResourceCategory *InitResourceCategory(const char *TypeName);
ResourceLoader   *InitResourceLoader();

void FreeResourceDirectory(ResourceDirectory *Directory);
void FreeResourcePack     (ResourcePack *Pack);

void FreeResourceCategory (ResourceCategory *Category);
void FreeResourceLoader   (ResourceLoader *Loader);

void LoadResource(ResourceLoader *Loader, const char *RelPath);

void          InsertResourceLoader(ResourceLoader *Loader, const char *Category, const ResourcePack *Pack, bool ForceCreate);
ResourcePack *GetResourcePack     (ResourceLoader *Loader, const char *Category, const char *Name);
char         *ReadResourceFile    (ResourceLoader *Loader, const char *Category, ResourcePath Path, size_t *Size);

ResourceDirectory *IterResources(const ResourceLoader *Loader, const char *Category, const char *Prefix, bool Recursive);

#ifdef __cplusplus
}
#endif

#endif