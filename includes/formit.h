// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_MAIN
#define FORMIT_MAIN 1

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

#include <appearance.h>
#include <data.h>
#include <git.h>
#include <logging.h>
#include <stage.h>

typedef struct FormitInstance FormitInstance; // Added keyword 'struct' for c capability

typedef Appearance       FormitAppearance;
typedef GitClientInfo    FormitClient;
typedef GitUserAuth      FormitGit;
typedef LoggerCollection FormitLogger;
typedef StagerInstance   FormitStager;
typedef FormitData       FormitStorage;

struct FormitInstance
{
    const char       *InstanceName;
    const char       *Version;

    FormitAppearance *AppearanceSettings;
    FormitClient      ClientInfo;
    FormitGit        *GitUser;
    FormitLogger     *Logger;
    FormitStager     *Stager;
    FormitStorage    *Storage;
};

#endif