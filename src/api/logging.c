// Code written by Fom477
// Copyright Fom477 2026

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include <logging.h>
#include <stdarg.h>

#define GENERAL "GENERAL"
#define GUNMU   "\033[0m"

void AddLogger(LoggerCollection *Loggers, const char *LevelName, const int BackgroundColor, const int FrontColor)
{
    Loggers->Size++;
    Logger **LoggerList = Loggers->Loggers;
    Logger **NewLoggerList = realloc(LoggerList, Loggers->Size * sizeof(Logger *));

    if (!NewLoggerList)
    {
        Loggers->Size--;
        return; // The most severe error ever caught
    }

    Logger *Log = malloc(sizeof(Logger));
    if (!Log)
    {
        Loggers->Size--;
        return;
    }

    Log->LevelName       = LevelName;
    Log->BackgroundColor = BackgroundColor;
    Log->FrontColor      = FrontColor;
    Log->CurrentPrefix   = NULL;
    Log->HasPrefix       = 0;

    NewLoggerList[Loggers->Size - 1] = Log;
    Loggers->Loggers = NewLoggerList;
}

void FreeLogger(LoggerCollection *Loggers)
{
    for (size_t I = 0; I < Loggers->Size; I++)
        free(Loggers->Loggers[I]);

    free(Loggers->Loggers);
    free(Loggers);
}

void Log(const LoggerCollection *Loggers, const int LoggerId, const char *Message)
{
    if (Loggers->Size <= LoggerId)
        return; // Error

    const Logger *Logger = Loggers->Loggers[LoggerId];

    int BgColorHex = Logger->BackgroundColor;
    int FtColorHex = Logger->FrontColor;

    // Process (color):
    // int color --- &color ---> int *color --- (LoggerColor *) color ---> LoggerColor *color --- *color ---> LoggerColor color
    // Directly read the int hex as the LoggerColor, which will directly fill each channel with the correct binary data at the address
    const LoggerColor BgColor = *(LoggerColor *) &BgColorHex;
    const LoggerColor FtColor = *(LoggerColor *) &FtColorHex;

    char Bg[64]; // Background
    char Ft[64]; // Front

    snprintf(Bg, sizeof(Bg), "\033[48;2;%d;%d;%dm", BgColor.ChannelR, BgColor.ChannelG, BgColor.ChannelB);
    snprintf(Ft, sizeof(Ft), "\033[38;2;%d;%d;%dm", FtColor.ChannelR, FtColor.ChannelG, FtColor.ChannelB);

    printf("%s%s[%s] [%s / %s] %s\n%s", Bg, Ft, Logger->HasPrefix? Logger->CurrentPrefix: GENERAL, Loggers->WorkerGroup, Logger->LevelName, Message, GUNMU);
}

void Log2(const LoggerCollection *Loggers, const int LoggerId, const char *Fmt, ...)
{
    if (Loggers->Size <= LoggerId)
        return; // Error

    const Logger *Logger = Loggers->Loggers[LoggerId];

    int BgColorHex = Logger->BackgroundColor;
    int FtColorHex = Logger->FrontColor;

    // Process (color):
    // int color --- &color ---> int *color --- (LoggerColor *) color ---> LoggerColor *color --- *color ---> LoggerColor color
    // Directly read the int hex as the LoggerColor, which will directly fill each channel with the correct binary data at the address
    const LoggerColor BgColor = *(LoggerColor *) &BgColorHex;
    const LoggerColor FtColor = *(LoggerColor *) &FtColorHex;

    char Bg[64]; // Background
    char Ft[64]; // Front

    snprintf(Bg, sizeof(Bg), "\033[48;2;%d;%d;%dm", BgColor.ChannelR, BgColor.ChannelG, BgColor.ChannelB);
    snprintf(Ft, sizeof(Ft), "\033[38;2;%d;%d;%dm", FtColor.ChannelR, FtColor.ChannelG, FtColor.ChannelB);

    printf("%s%s[%s] [%s / %s] ", Bg, Ft, Logger->HasPrefix? Logger->CurrentPrefix: GENERAL, Loggers->WorkerGroup, Logger->LevelName);

    size_t Index = 0;
    size_t Argo  = 0; // Argument offset
    va_list Args;
    va_start(Args, Fmt);

    while (Fmt[Index] != '\0')
    {
        const char Char = Fmt[Index];
        if (Char == '%')
        {
            Index += 2;
            switch (Fmt[Index - 1])
            {
                case 'c':
                {
                    const char Value = va_arg(Args, int);
                    putc(Value, stdout);
                    Argo++;
                    continue;
                }

                case 'd':
                {
                    const int Value = va_arg(Args, int);
                    printf("%d", Value);
                    Argo++;
                    continue;
                }

                case 'f':
                {
                    const double Value = va_arg(Args, double);
                    printf("%f", Value);
                    Argo++;
                    continue;
                }

                case 'l':
                {
                    const long Value = va_arg(Args, long);
                    printf("%ld", Value);
                    Argo++;
                    continue;
                }

                case 's':
                {
                    const char *Value = va_arg(Args, char *);
                    puts(Value);
                    Argo++;
                    continue;
                }

                case 'u':
                {
                    const size_t Value = va_arg(Args, size_t);
                    printf("%zu", Value);
                    Argo++;
                    continue;
                }

                default:
                    Index -= 2;
            }
        }

        putc(Char, stdout);
        Index++;
    }

    printf("\n%s", GUNMU);
}

void RemovePrefix(const LoggerCollection *Loggers)
{
    for (int I = 0; I < Loggers->Size; I++)
    {
        Loggers->Loggers[I]->CurrentPrefix = NULL;
        Loggers->Loggers[I]->HasPrefix     = 0;
    }
}

void SwitchPrefix(const LoggerCollection *Loggers, const char *Prefix)
{
    for (int I = 0; I < Loggers->Size; I++)
    {
        Loggers->Loggers[I]->CurrentPrefix = (char *) Prefix;
        Loggers->Loggers[I]->HasPrefix     = 1;
    }
}

LoggerCollection *InitLoggerDefault(const char *Name)
{
    LoggerCollection *Loggers = malloc(sizeof(LoggerCollection));
    Loggers->Loggers = malloc(1);

    if (!Loggers)
        return NULL; // Usually this won't happen

    Loggers->WorkerGroup = Name;
    Loggers->Size        = 0;

    AddLogger(Loggers, "Info ", 0x000000, 0xFFFFFF);
    AddLogger(Loggers, "Warn ", 0xFFC000, 0xFFFFFF);
    AddLogger(Loggers, "Error", 0xFF0000, 0xFFFFFF);
    AddLogger(Loggers, "Fatal", 0xFF0000, 0x0000FF);
    AddLogger(Loggers, "Crash", 0xFF00FF, 0xFFFFFF);
    AddLogger(Loggers, "Debug", 0xFFFFFF, 0x000000);
    return Loggers;
}