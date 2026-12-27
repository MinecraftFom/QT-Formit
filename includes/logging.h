// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_LOGGING
#define FORMIT_LOGGING 1

#include <stddef.h>

#include <properties.h>

#define INFO  0
#define WARN  1
#define ERROR 2
#define FATAL 3
#define CRASH 4
#define DEBUG 5

typedef struct Logger           Logger;
typedef struct LoggerCollection LoggerCollection;
typedef struct __RGB            LoggerColor;

struct Logger
{
    const char *LevelName;

    char       *CurrentPrefix;
    int         HasPrefix;

    int         BackgroundColor, FrontColor;
};

struct LoggerCollection
{
    const char *WorkerGroup;

    size_t   Size;
    Logger **Loggers;
};

// Memory layout based
#if IS_LITTLE_ENDIAN
struct __RGB
{
    unsigned char ChannelB, ChannelG, ChannelR, ChannelA;
};
#elif IS_BIG_ENDIAN
struct __RGB
{
    unsigned char ChannelA, ChannelR, ChannelG, ChannelB;
};
#else
#error What in hell is going on
#endif

#ifdef __cplusplus
extern "C"
{
#endif

void AddLogger   (LoggerCollection *Loggers, const char *LevelName, int BackgroundColor, int FrontColor);
void FreeLogger  (LoggerCollection *Loggers);
void Log         (const LoggerCollection *Loggers, int LoggerId, const char *Message);
void Log2        (const LoggerCollection *Loggers, int LoggerId, const char *Fmt, ...);
void RemovePrefix(const LoggerCollection *Loggers);
void SwitchPrefix(const LoggerCollection *Loggers, const char *Prefix);

LoggerCollection *InitLoggerDefault(const char *Name);

#ifdef __cplusplus
}
#endif

#endif