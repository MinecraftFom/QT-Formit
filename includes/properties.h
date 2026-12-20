// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_PROPERTIES
#define FORMIT_PROPERTIES 1

#ifndef __cplusplus
typedef enum SystemType SystemType;
#endif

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

#define SUPPORTED_PLATFORM_COUNT 7

enum SystemType
{
    ANDROID,
    APPLE,
    IPHONE,
    LINUX,
    MACOS,
    UNDEFINED,
    WINDOWS,
};

#if defined(__ANDROID__)
#define SYSTEM ANDROID
#elif defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_MAC
#if TARGET_OS_IPHONE
#define SYSTEM IPHONE
#else
#define SYSTEM MACOS
#endif
#else
#define SYSTEM APPLE
#endif
#elif defined(__linux__)
#define SYSTEM LINUX
#elif defined(_WIN32) || defined (_WIN64)
#define SYSTEM WINDOWS
#else
#define SYSTEM UNDEFINED
#endif

#endif