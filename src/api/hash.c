// Code written by Fom477
// Copyright Fom477 2026

#include <string.h>

#include <api/hash.h>

static constexpr size_t MagicNumber  = 1099511628211ULL; // Magic number
static constexpr size_t MagicNumber2 = 0x9E3779B97F4A7C15ULL; // Magic number 2

size_t CalculateHash(const char *String)
{
    size_t       Hash = 14695981039346656037ULL;
    const size_t Len  = strlen(String);

    for (int Index = 0; Index < Len && String[Index] != '\0'; Index++)
    {
        const unsigned char Char = (unsigned char) String[Index];
        Hash ^= (size_t) Char;
        Hash *= MagicNumber;
    }

    return Hash;
}

size_t CombineHash(const size_t Hash0, const size_t Hash1)
{
    return Hash0 ^ Hash1 + MagicNumber2 + (Hash0 << 6) + (Hash0 >> 2);
}