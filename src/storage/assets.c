// Code written by Fom477
// Copyright Fom477 2026

#define STB_IMAGE_IMPLEMENTATION

#include <api/hash.h>
#include <assets.h>
#include <errno.h>
#include <fcntl.h>
#include <json_object.h>
#include <json_tokener.h>
#include <unistd.h>
#include <sys/stat.h>

#include <third_party_includes/stb_image.h>

static Assets *HandleColor(char *Raw, AssetsLocation Location, size_t Size);
static Assets *HandleImage(char *Raw, AssetsLocation Location, size_t Size);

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

// Assets

Assets *CreateAsset(const AssetsType Type, const AssetsLocation Location, void *Data)
{
    Assets *Asset = malloc(sizeof(Assets));
    Asset->Location = Location;
    Asset->Type     = Type;
    Asset->Data     = Data;
    return Asset;
}

Assets *CreateAssets(AssetsManager *Manager, const AssetsType Type, const AssetsLocation Location, void *Data)
{
    Assets *Asset = CreateAsset(Type, Location, Data);
    Insert(Manager, Asset);
    return Asset;
}

void FreeAssetsManager(AssetsManager *Manager)
{
    for (size_t Index = 0; Index < Manager->CollectedAssetsSize; Index++)
    {
        free(Manager->AssetSet[Index]->Data);
        free(Manager->AssetSet[Index]);
    }

    FreeLogger(Manager->Logger);
    free(Manager->IndexArray);
    free(Manager->AssetSet);
    free(Manager);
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
    size_t  *IndexArray = Manager->IndexArray;

    Assets **NewAssetsList = realloc(AssetsList, Manager->CollectedAssetsSize * sizeof(Assets *));
    size_t  *NewIndexArray = realloc(IndexArray, Manager->CollectedAssetsSize * sizeof(size_t));

    if (!NewAssetsList || !NewIndexArray)
    {
        Log(Manager->Logger, FATAL, "OOM: Out of memory");
        Manager->CollectedAssetsSize--;
        return;
    }

    Manager->AssetSet   = NewAssetsList;
    Manager->IndexArray = NewIndexArray;

    const size_t Hash  = CalculateLocationHash(Asset->Location);
    const size_t Index = FindIndex(Manager, Hash);

    for (size_t I = Manager->CollectedAssetsSize; Index < I; I--)
    {
        Manager->IndexArray[I] = Manager->IndexArray[I - 1];
        Manager->AssetSet[I]   = Manager->AssetSet[I - 1];
    }

    Manager->AssetSet[Index]   = (Assets *) Asset;
    Manager->IndexArray[Index] = Hash;
}

void Load(AssetsManager *Manager, const AssetsRoute *Route)
{
    const int Fd = openat(Manager->Fd, Route->FilePath, O_RDONLY);
    if (Fd < 0)
    {
        Log(Manager->Logger, ERROR, "IO: Invalid file");
        return;
    }

    struct stat Stats;
    if (fstat(Fd, &Stats) < 0)
    {
        Log(Manager->Logger, ERROR, "IO: Invalid stats");
        close(Fd);
        return;
    }

    if (!S_ISREG(Stats.st_mode))
    {
        Log(Manager->Logger, ERROR, "IO: Invalid file type, not regular");
        close(Fd);
        return;
    }

    const size_t FileSize = Stats.st_size;
    char *Buffer = malloc(sizeof(char) * (FileSize + 1)); // 1 byte more for '\0'

    size_t Total = 0;

    while (Total < FileSize)
    {
        const ssize_t ByteCount = read(Fd, Buffer + Total, FileSize - Total);
        if (ByteCount > 0)
            Total += ByteCount;
        else if (ByteCount == 0)
            break;
        else
        {
            if (errno == EINTR)
                continue;

            Log(Manager->Logger, ERROR, "IO: Read error");
            close(Fd);
            free(Buffer);
            return;
        }
    }

    Buffer[Total] = '\0';

    Assets *Asset;

    if (Route->Type == COLOR)
        Asset = HandleColor(Buffer, Route->Location, Total);
    else if (Route->Type == COLOR)
        Asset = HandleImage(Buffer, Route->Location, Total);
    else
        goto Exit;

    if (!Asset)
    {
        Log(Manager->Logger, ERROR, "Parser: unrecognized type");
        goto Exit;
    }

    Insert(Manager, Asset);
Exit:
    free(Buffer);
    close(Fd);
}

// Assets Routes

AssetsRoute *CreateAssetsRoute(const char *FilePath, const AssetsType Type, const AssetsLocation Location)
{
    AssetsRoute *Route = malloc(sizeof(AssetsRoute));
    Route->FilePath = FilePath;
    Route->Type     = Type;
    Route->Location = Location;
    return Route;
}

AssetsRoute *CreateAssetsRoutes(AssetsSchedule *Scheduler, const char *FilePath, const AssetsType Type, const AssetsLocation Location)
{
    AssetsRoute *Route = CreateAssetsRoute(FilePath, Type, Location);
    InsertAssetsRoute(Scheduler, Route);
    return Route;
}

void FreeAssetsSchedule(AssetsSchedule *Scheduler)
{
    for (size_t Index = 0; Index < Scheduler->Size; Index++)
        free(Scheduler->Routes[Index]);

    free(Scheduler->Routes);
    free(Scheduler);
}

inline Assets *HandleColor(char *Raw, const AssetsLocation Location, const size_t Size)
{
    json_object *JsonObject = json_tokener_parse(Raw);
    if (!JsonObject)
        return NULL;

    json_object *ColorList, *ColorType;
    json_object_object_get_ex(JsonObject, "color", &ColorList);
    json_object_object_get_ex(JsonObject, "type", &ColorType);

    if (!ColorList || !ColorType)
    {
        json_object_put(JsonObject);
        if (ColorList) json_object_put(ColorList);
        if (ColorType) json_object_put(ColorType);
        return NULL;
    }

    const int Type = json_object_get_int(ColorType);
    AssetsColor *Colors = malloc(sizeof(AssetsColor));
    Colors->Type = Type;

    if (Type == 0)
    {
        // Single
        AssetsColor *NewBuffer = realloc(Colors, sizeof(AssetsColor) + sizeof(unsigned int));
        if (!NewBuffer)
        {
            free(Colors);
            json_object_put(JsonObject);
            json_object_put(ColorList);
            json_object_put(ColorType);
            return NULL;
        }

        Colors = NewBuffer;
        const unsigned int Color = json_object_get_int(ColorList);
        Colors->ColorCount = 1;
        Colors->Colors[0]  = Color;
    } else if (Type == 1)
    {
        // Gradient
        const size_t Length = json_object_array_length(ColorList);
        AssetsColor *NewBuffer = realloc(Colors, sizeof(AssetsColor) + sizeof(unsigned int) * Length);
        if (!NewBuffer)
        {
            free(Colors);
            json_object_put(JsonObject);
            json_object_put(ColorList);
            json_object_put(ColorType);
            return NULL;
        }

        Colors = NewBuffer;
        Colors->ColorCount = Length;

        for (size_t Index = 0; Index < Length; Index++)
            Colors->Colors[Index] = json_object_get_int(json_object_array_get_idx(ColorList, Index));
    } else
    {
        // What the heck?
        json_object_put(JsonObject);
        json_object_put(ColorList);
        json_object_put(ColorType);
        return NULL;
    }

    json_object_put(JsonObject);
    json_object_put(ColorList);
    json_object_put(ColorType);
    return CreateAsset(COLOR, Location, Colors);
}

inline Assets *HandleImage(char *Raw, const AssetsLocation Location, const size_t Size)
{
    int W, H, N;
    unsigned char *PixelData = stbi_load_from_memory((stbi_uc *) Raw, (int) Size, &W, &H, &N, 4); // Always 4 channels

    AssetsImage *Asset = malloc(sizeof(AssetsImage));
    Asset->Width    = W;
    Asset->Height   = H;
    Asset->Channels = N;
    Asset->Pixels   = PixelData;
    return CreateAsset(IMAGE, Location, Asset);
}

void InsertAssetsRoute(AssetsSchedule *Scheduler, const AssetsRoute *Route)
{
    Scheduler->Size++;
    AssetsRoute **Routes = Scheduler->Routes;
    AssetsRoute **NewRoutes = realloc(Routes, Scheduler->Size * sizeof(AssetsRoute *));
    if (!NewRoutes)
    {
        Log(Scheduler->Logger, FATAL, "OOM: Out of memory");
        Scheduler->Size--;
        return;
    }

    Scheduler->Routes = NewRoutes;
    Scheduler->Routes[Scheduler->Size - 1] = (AssetsRoute *) Route;
}

AssetsManager *InitAssetsManager(const int Fd)
{
    AssetsManager *Manager = malloc(sizeof(AssetsManager));
    Manager->Fd                  = Fd;
    Manager->CollectedAssetsSize = 0;
    Manager->IndexArray          = NULL;
    Manager->AssetSet            = NULL;
    Manager->Logger              = InitLoggerDefault("Assets-Manager");
    return Manager;
}

AssetsSchedule *InitAssetsSchedule(const AssetsManager *Parent)
{
    AssetsSchedule *Scheduler = malloc(sizeof(AssetsSchedule));
    Scheduler->Size   = 0;
    Scheduler->Routes = NULL;
    Scheduler->Logger = Parent->Logger;
    return Scheduler;
}