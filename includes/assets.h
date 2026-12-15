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
typedef struct AssetsRoute    AssetsRoute;
typedef struct AssetsSchedule AssetsSchedule;

typedef struct AssetsColor AssetsColor;
typedef struct AssetsImage AssetsImage;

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
    int Fd;

    LoggerCollection *Logger;

    size_t CollectedAssetsSize;

    size_t  *IndexArray;
    Assets **AssetSet;
};

struct AssetsRoute
{
    const char    *FilePath; // Relative

    AssetsType     Type;
    AssetsLocation Location;
};

struct AssetsSchedule
{
    LoggerCollection *Logger;

    size_t        Size;
    AssetsRoute **Routes;
};

struct Assets
{
    AssetsType     Type;
    AssetsLocation Location;
    void          *Data;
};

struct AssetsColor
{
    int Type; // 0 -> Single, 1 -> Gradient
    size_t ColorCount;
    unsigned int Colors[]; // Each int refers to a full rgb hex
};

struct AssetsImage
{
    unsigned char *Pixels;
    int Width, Height, Channels; // Usually, channel count is 4, referring R, G, B, A
};

#ifdef __cplusplus
extern "C"
{
#endif
size_t  CalculateLocationHash(AssetsLocation Location);
size_t  FindIndex            (const AssetsManager *Manager, size_t Hash);

// Assets
Assets *CreateAsset          (AssetsType Type, AssetsLocation Location, void *Data);
Assets *CreateAssets         (AssetsManager *Manager, AssetsType Type, AssetsLocation Location, void *Data);
void    FreeAssetsManager    (AssetsManager *Manager);
Assets *Get                  (const AssetsManager *Manager, AssetsLocation Location);
void    Insert               (AssetsManager *Manager, const Assets *Assets);

void    Load                 (AssetsManager *Manager, const AssetsRoute *Route);

// Assets Routes
AssetsRoute *CreateAssetsRoute (const char *FilePath, AssetsType Type, AssetsLocation Location);
AssetsRoute *CreateAssetsRoutes(AssetsSchedule *Scheduler, const char *FilePath, AssetsType Type, AssetsLocation Location);
void         FreeAssetsSchedule(AssetsSchedule *Scheduler);
void         InsertAssetsRoute (AssetsSchedule *Scheduler, const AssetsRoute *Route);

// Initialization
AssetsManager  *InitAssetsManager(int Fd);
AssetsSchedule *InitAssetsSchedule(const AssetsManager *Parent);

#ifdef __cplusplus
}
#endif

#endif