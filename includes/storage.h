// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_STORAGE
#define FORMIT_STORAGE 1
#include <json-c/json_object.h>

typedef struct DataPath DataPath;

struct DataPath
{
    int         Depth;
    const char *Paths[]; // The actual size should be depth + 1
};

#define PATH(P) ResolvePath(P)

#ifdef __cplusplus
extern "C"
{
#endif
// Warning:
// All of the below functions will
// consume the paths input. Be aware
// of it. Never reuse one path pointer
// twice. The best way is to warp
// string using PATH()

int         GetDataBool    (DataPath *Path, DataPath *JsonPath, int FD);
double      GetDataDouble  (DataPath *Path, DataPath *JsonPath, int FD);
float       GetDataFloat   (DataPath *Path, DataPath *JsonPath, int FD);
int         GetDataInt     (DataPath *Path, DataPath *JsonPath, int FD);
long        GetDataLong    (DataPath *Path, DataPath *JsonPath, int FD);
long long   GetDataLongLong(DataPath *Path, DataPath *JsonPath, int FD);
const char *GetDataString  (DataPath *Path, DataPath *JsonPath, int FD);

void StoreDataBool    (DataPath *Path, DataPath *JsonPath, int FD, int Bool);
void StoreDataDouble  (DataPath *Path, DataPath *JsonPath, int FD, double Double);
void StoreDataFloat   (DataPath *Path, DataPath *JsonPath, int FD, float Float);
void StoreDataInt     (DataPath *Path, DataPath *JsonPath, int FD, int Int);
void StoreDataLong    (DataPath *Path, DataPath *JsonPath, int FD, long Long);
void StoreDataLongLong(DataPath *Path, DataPath *JsonPath, int FD, long long Long);
void StoreDataString  (DataPath *Path, DataPath *JsonPath, int FD, const char *String);

DataPath *ResolvePath(const char *Path);
#ifdef __cplusplus
}
#endif

int          OpenOrCreateFile(const DataPath *Path, int DirFD);
json_object *OpenOrCreateJson(const DataPath *JsonPath, json_object **RootDest, int FileFD);

#endif