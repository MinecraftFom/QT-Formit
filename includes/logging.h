// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_LOGGING
#define FORMIT_LOGGING 1

#include <stddef.h>

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && defined(__ORDER_BIG_ENDIAN__)
    #if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        #define IS_LITTLE_ENDIAN 1
        #define IS_BIG_ENDIAN    0
    #elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
        #define IS_LITTLE_ENDIAN 0
        #define IS_BIG_ENDIAN    1
    #endif
#elif defined(_WIN32) || defined(__x86_64__) || defined(__i386__) || defined(__aarch64__) || defined(__ARMEL__)
    #define IS_LITTLE_ENDIAN 1
    #define IS_BIG_ENDIAN    0
#elif defined(__ARMEB__) || defined(__THUMBEB__) || defined(__AARCH64EB__) || defined(_MIBSEB) || defined(__MIPSEB)
    #define IS_LITTLE_ENDIAN 0
    #define IS_BIG_ENDIAN    1
#endif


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
void Free        (LoggerCollection *Loggers);
void Log         (const LoggerCollection *Loggers, int LoggerId, const char *Message);
void RemovePrefix(const LoggerCollection *Loggers);
void SwitchPrefix(const LoggerCollection *Loggers, const char *Prefix);

LoggerCollection *InitLoggerDefault(const char *Name);

#ifdef __cplusplus
}
#endif

#endif