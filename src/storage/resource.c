// Code written by Fom477
// Copyright Fom477 2026 - 2027

#include <json_object.h>
#include <json_tokener.h>
#include <stdlib.h>
#include <string.h>

#include <api/hash.h>
#include <resource.h>

char *ReadFromPath(zip_t *ZipFile, const char *Path, size_t *Size);

static size_t FindIndexCategory(const ResourceCategory *Category, const size_t Hash)
{
    size_t Left = 0, Right = Category->Count, Mid;

    while (Mid = Left + (Right - Left) / 2, Left < Right)
        if (Category->IndexHash[Mid] < Hash)
            Left = Mid + 1;
        else
            Right = Mid;

    return Left;
}

static size_t FindIndexLoader(const ResourceLoader *Loader, const size_t Hash)
{
    size_t Left = 0, Right = Loader->Count, Mid;

    while (Mid = Left + (Right - Left) / 2, Left < Right)
        if (Loader->IndexHash[Mid] < Hash)
            Left = Mid + 1;
        else
            Right = Mid;

    return Left;
}

static ResourceCategory *GetOrCreateResourceCategory(ResourceLoader *Loader, const char *Category, const bool ForceCreate)
{
    const size_t Hash     = CalculateHash(Category);
    const size_t Location = FindIndexLoader(Loader, Hash);
    ResourceCategory *CategoryObject;
    if (Location < Loader->Count && (CategoryObject = Loader->Categories[Location]) != NULL && CalculateHash(CategoryObject->TypeName) == Hash)
        return CategoryObject;

    if (!ForceCreate)
        return NULL;

    Loader->Count++;
    ResourceCategory **List       = Loader->Categories;
    size_t            *IndexArray = Loader->IndexHash;

    ResourceCategory **NewList       = realloc(List, Loader->Count * sizeof(ResourceCategory *));
    size_t            *NewIndexArray = realloc(IndexArray, Loader->Count * sizeof(size_t));

    if (!NewList || !NewIndexArray)
    {
        Log(Loader->Logger, FATAL, "OOM: Out of memory");
        Loader->Count--;
        return NULL;
    }

    Loader->Categories = NewList;
    Loader->IndexHash  = NewIndexArray;

    for (size_t I = Loader->Count; Location < I; I--)
    {
        Loader->IndexHash[I]  = Loader->IndexHash[I - 1];
        Loader->Categories[I] = Loader->Categories[I - 1];
    }

    Loader->IndexHash[Location]  = Hash;
    Loader->Categories[Location] = InitResourceCategory(Category);
    return Loader->Categories[Location];
}

size_t CalculateResourcePathHash(ResourcePath Path)
{
    size_t Hash = 0;
    Hash = CombineHash(Hash, CalculateHash(Path.Owner));
    Hash = CombineHash(Hash, CalculateHash(Path.Path));
    return Hash;
}

ResourcePack *CreateResourcePack(const char *Name, const char *DisplayName, const zip_t *ZipFile)
{
    ResourcePack *Pack = malloc(sizeof(ResourcePack));
    Pack->DisplayName = DisplayName;
    Pack->Name        = Name;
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

void LoadResource(ResourceLoader *Loader, const char *RelPath)
{
    int Err = 0;
    zip_t *ZipFile = zip_open(RelPath, ZIP_RDONLY, &Err);
    if (!ZipFile)
    {
        zip_error_t Error;
        zip_error_init_with_code(&Error, Err);
        Log2(Loader->Logger, ERROR, "Failed to load zip %s: \n%s", RelPath, zip_error_strerror(&Error));
        return;
    }

    size_t Size = 0;
    char *Announcing = ReadFromPath(ZipFile, "./resource_pack.fpi", &Size); // Fpi = formit pack info

    if (Announcing == NULL || Size == 0)
    {
        zip_close(ZipFile); // Invalid file
        return;
    }

    json_object *JsonObject = json_tokener_parse(Announcing);
    json_object *DisplayNameObject;
    json_object *NameObject;
    json_object *FieldsObject;

    const char *DisplayName;
    const char *Name;

    json_object_object_get_ex(JsonObject, "display_name", &DisplayNameObject);
    json_object_object_get_ex(JsonObject, "name",         &NameObject);
    json_object_object_get_ex(JsonObject, "fields",       &FieldsObject);

    if (DisplayNameObject && NameObject && FieldsObject && (DisplayName = json_object_get_string(DisplayNameObject)) != NULL && (Name = json_object_get_string(NameObject)) != NULL)
    {
        const ResourcePack *Pack = CreateResourcePack(Name, DisplayName, ZipFile);
        InsertResourceLoader(Loader, "general", Pack, true);

        for (size_t Index = 0; Index < json_object_array_length(FieldsObject); Index++)
        {
            json_object *CategoryObject = json_object_array_get_idx(FieldsObject, Index);
            if (!CategoryObject)
                continue;

            const char *Category = json_object_get_string(CategoryObject);
            if (!Category)
                continue;

            InsertResourceLoader(Loader, Category, Pack, true);
        }
    }

    json_object_put(JsonObject);
    free(Announcing); // Free
}

void InsertResourceLoader(ResourceLoader *Loader, const char *Category, const ResourcePack *Pack, const bool ForceCreate)
{
    ResourceCategory *CategoryObject = GetOrCreateResourceCategory(Loader, Category, ForceCreate);
    if (CategoryObject)
        return; // The error has already been printed

    CategoryObject->Count++;
    ResourcePack **List       = CategoryObject->Pack;
    size_t        *IndexArray = CategoryObject->IndexHash;

    ResourcePack **NewList       = realloc(List, CategoryObject->Count * sizeof(ResourcePack *));
    size_t        *NewIndexArray = realloc(IndexArray, CategoryObject->Count * sizeof(size_t));

    if (!NewList || !NewIndexArray)
    {
        Log(Loader->Logger, FATAL, "OOM: Out of memory");
        CategoryObject->Count--;
        return;
    }

    CategoryObject->Pack      = NewList;
    CategoryObject->IndexHash = NewIndexArray;

    const size_t Hash  = CalculateHash(Pack->Name);
    const size_t Index = FindIndexCategory(CategoryObject, Hash);

    for (size_t I = CategoryObject->Count; Index < I; I--)
    {
        CategoryObject->IndexHash[I] = CategoryObject->IndexHash[I - 1];
        CategoryObject->Pack[I]      = CategoryObject->Pack[I - 1];
    }

    CategoryObject->Pack[Index]      = (ResourcePack *) Pack;
    CategoryObject->IndexHash[Index] = Hash;
}

ResourcePack *GetResourcePack(ResourceLoader *Loader, const char *Category, const char *Name)
{
    ResourceCategory *CategoryObject = GetOrCreateResourceCategory(Loader, Category, false);
    if (!CategoryObject)
        return NULL;

    const size_t Hash  = CalculateHash(Name);
    const size_t Index = FindIndexCategory(CategoryObject, Hash);

    ResourcePack *Pack;
    if (CategoryObject->Count <= Index || (Pack = CategoryObject->Pack[Index]) == NULL || CalculateHash(Pack->Name) != Hash)
        return NULL;

    return Pack;
}

// Don't forget to free!
char *ReadResourceFile(ResourceLoader *Loader, const char *Category, const ResourcePath Path, size_t *Size)
{
    char *Dup = strdup(Category);
    char *Dir = strcat(Dup, Path.Path);

    const ResourcePack *Pack = GetResourcePack(Loader, Category, Path.Owner);

    char *Data = ReadFromPath(Pack->ZipFile, Dir, Size);
    free(Dup);
    free(Dir);
    return Data;
}

char *ReadFromPath(zip_t *ZipFile, const char *Path, size_t *Size)
{
    zip_stat_t Stat;

    if (zip_stat(ZipFile, Path, 0, &Stat) /* != 0*/)
        goto Error;

    zip_file_t *File = zip_fopen(ZipFile, Path, 0);
    if (!File)
        goto Error;

    char *Buffer = malloc((Stat.size + 1) * sizeof(char)); // One extra char for '\0'
    if (!Buffer)
        goto Error;

    const zip_int64_t ByteSize = zip_fread(File, Buffer, Stat.size);
    if (ByteSize <= 0)
    {
        free(Buffer);
        goto Error;
    }

    Buffer[ByteSize] = '\0';
    *Size = ByteSize;
    return Buffer;

Error:
    *Size = 0;
    return NULL;
}