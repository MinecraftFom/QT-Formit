// Code written by Fom477
// Copyright Fom477 2026

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <json-c/json_util.h>
#include <sys/stat.h>

#include <storage.h>

#include <stddef.h> // Standard NULL: the old "#define NULL nullptr" hack
                    // breaks on the NDK's clang, where nullptr is not a
                    // keyword in C mode
                    // COMMENT: In c23 standard, nullptr had actually become
                    // a keyword in C mode, but for capability issues, we
                    // still attend to use stddef.h (clangd crying)

#define START_READING(DEFAULT, TYPE) \
    TYPE Result = DEFAULT; \
    if (Path == NULL || JsonPath == NULL || FD == -1) goto Exit2; \
    const int JFD = OpenOrCreateFile(Path, FD); \
    if (JFD == -1) goto Exit2; \
    if (lseek(JFD, 0, SEEK_SET) == -1) goto Exit; \
    json_object *Root; \
    json_object *Object = OpenOrCreateJson(JsonPath, &Root, JFD); \
    json_object *Object2; \
    json_object_object_get_ex(Object, JsonPath->Paths[JsonPath->Depth], &Object2);

#define STOP_READING(DEFAULT, TYPE) \
    json_object_put(Root); \
    Exit: \
    close(JFD); \
    Exit2: \
    FreeDataPath(Path); \
    FreeDataPath(JsonPath); \
    return (TYPE) Result;

#define START_READING_2(DEFAULT) \
    START_READING(DEFAULT, typeof(DEFAULT))

#define STOP_READING_2(DEFAULT) \
    STOP_READING(DEFAULT, typeof(DEFAULT))

#define READ_FUNCTION_TEMPLATE(JFN, DEF, TYPE) \
    { \
    START_READING(DEF, TYPE) \
    Result = JFN(Object2); \
    STOP_READING(DEF, TYPE) \
    }

#define READ_FUNCTION_TEMPLATE_2(JFN, DEF) \
    READ_FUNCTION_TEMPLATE(JFN, DEF, typeof(DEF))

#define START_STORING \
    if (Path == NULL || JsonPath == NULL || FD == -1) goto Exit3; \
    const int JFD = OpenOrCreateFile(Path, FD); \
    if (JFD == -1) goto Exit3; \
    if (lseek(JFD, 0, SEEK_SET) == -1) goto Exit2; \
    json_object *Root; \
    json_object *Object = OpenOrCreateJson(JsonPath, &Root, JFD);

#define STOP_STORING \
    if (ftruncate(JFD, 0) == -1 || lseek(JFD, 0, SEEK_SET) == -1) goto Exit; \
    json_object_to_fd(JFD, Root, JSON_C_TO_STRING_PRETTY | JSON_C_TO_STRING_PRETTY_TAB | JSON_C_TO_STRING_SPACED); \
    Exit: \
    json_object_put(Root); \
    Exit2: \
    close(JFD); \
    Exit3: \
    FreeDataPath(Path); \
    FreeDataPath(JsonPath);

#define STORE_FUNCTION_TEMPLATE(ARG, JFN) \
    { \
    START_STORING \
    json_object *Object2 = JFN(ARG); \
    if (!Object2) goto Exit; \
    if (json_object_object_add(Object, JsonPath->Paths[JsonPath->Depth], Object2) != 0) json_object_put(Object2); \
    STOP_STORING \
    }

static void FreeDataPath(DataPath *Dp);

int GetDataBool(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE_2(json_object_get_boolean, 0)

double GetDataDouble(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE(json_object_get_double, 0.0, double)

float GetDataFloat(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE(json_object_get_double, 0.0, float)

int GetDataInt(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE_2(json_object_get_int, 0)

long GetDataLong(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE_2(json_object_get_int, 0L)

long long GetDataLongLong(DataPath *Path, DataPath *JsonPath, const int FD)
    READ_FUNCTION_TEMPLATE_2(json_object_get_int64, 0LL)

// String reads must copy out before the JSON tree is released by
// STOP_READING, and callers own the returned heap string
const char *GetDataString(DataPath *Path, DataPath *JsonPath, const int FD)
{
    START_READING(NULL, const char *)

    const char *Raw = Object2? json_object_get_string(Object2): NULL;
    Result = Raw? strdup(Raw): NULL;

    STOP_READING(NULL, const char *)
}

void StoreDataBool    (DataPath *Path, DataPath *JsonPath, const int FD, const int Bool)
    STORE_FUNCTION_TEMPLATE(Bool, json_object_new_boolean)

void StoreDataDouble  (DataPath *Path, DataPath *JsonPath, const int FD, const double Double)
    STORE_FUNCTION_TEMPLATE(Double, json_object_new_double)

void StoreDataFloat   (DataPath *Path, DataPath *JsonPath, const int FD, const float Float)
    STORE_FUNCTION_TEMPLATE(Float, json_object_new_double)

void StoreDataInt     (DataPath *Path, DataPath *JsonPath, const int FD, const int Int)
    STORE_FUNCTION_TEMPLATE(Int, json_object_new_int)

void StoreDataLong    (DataPath *Path, DataPath *JsonPath, const int FD, const long Long)
    STORE_FUNCTION_TEMPLATE(Long, json_object_new_int)

void StoreDataLongLong(DataPath *Path, DataPath *JsonPath, const int FD, const long long Long)
    STORE_FUNCTION_TEMPLATE(Long, json_object_new_int64)

void StoreDataString(DataPath *Path, DataPath *JsonPath, const int FD, const char *String)
    STORE_FUNCTION_TEMPLATE(String, json_object_new_string)

int OpenOrCreateFile(const DataPath *Path, const int DirFD)
{
    if (Path == NULL || DirFD == -1)
        return -1;

    int CurrentFD = DirFD;
    int OwnsFD    = 0;

    for (int I = 0; I < Path->Depth; I++)
    {
        const char *CurrentPath = Path->Paths[I];
        if (!CurrentPath || CurrentPath[0] == '\0')
            continue;

        if (mkdirat(CurrentFD, CurrentPath, 0755) == -1 && errno != EEXIST)
        {
            if (OwnsFD)
                close(CurrentFD);

            return -1;
        }

        const int NextFd = openat(CurrentFD, CurrentPath, O_RDONLY | O_DIRECTORY);

        if (NextFd == -1)
        {
            if (OwnsFD)
                close(CurrentFD);

            return -1;
        }

        if (OwnsFD)
            close(CurrentFD);

        CurrentFD = NextFd;
        OwnsFD = 1;
    }

    const int ResultFD = openat(CurrentFD, Path->Paths[Path->Depth], O_RDWR | O_CREAT, 0644);
    if (OwnsFD)
        close(CurrentFD);

    return ResultFD;
}

json_object *OpenOrCreateJson(const DataPath *JsonPath, json_object **RootDest, const int FileFD)
{
    if (!JsonPath || FileFD == -1)
        return NULL;

    json_object *JsonObjectRoot = json_object_from_fd(FileFD);
    if (!JsonObjectRoot)
        JsonObjectRoot = json_object_new_object();

    json_object *JsonObject = JsonObjectRoot;

    for (int I = 0; I < JsonPath->Depth; I++)
    {
        const char *Path = JsonPath->Paths[I];
        if (!Path || Path[0] == '\0')
            continue;

        if (!json_object_is_type(JsonObject, json_type_object))
            JsonObject = json_object_new_object();

        json_object *Existing = NULL;
        if (json_object_object_get_ex(JsonObject, Path, &Existing) && json_object_is_type(Existing, json_type_object))
        {
            JsonObject = Existing;
            continue;
        }

        json_object *Child = json_object_new_object();
        if (!Child)
        {
            json_object_put(JsonObjectRoot);
            return NULL; // Error
        }

        if (json_object_object_add(JsonObject, Path, Child) != 0)
        {
            json_object_put(Child);
            json_object_put(JsonObjectRoot);
            return NULL;
        }

        JsonObject = Child;
    }

    *RootDest = JsonObjectRoot;
    return JsonObject;
}

DataPath *ResolvePath(const char *Path)
{
    int Size = 0;
    char *Pth = strdup(Path);
    DataPath *Dp = malloc(sizeof(DataPath));
    Dp->Depth = 0;

    char *SavePtr = NULL;
    for (const char *Tok = strtok_r(Pth, "/", &SavePtr); Tok; Tok = strtok_r(NULL, "/", &SavePtr))
    {
        DataPath *NDp = realloc(Dp, sizeof(DataPath) + sizeof(char *) * (Size + 1));
        if (!NDp)
        {
            free(Dp);
            free(Pth);
            return NULL;
        }

        Dp = NDp;
        Dp->Paths[Size++] = strdup(Tok);
    }

    Dp->Depth = Size - 1;
    return Dp;
}

static void FreeDataPath(DataPath *Dp)
{
    if (!Dp)
        return;

    free(Dp);
}