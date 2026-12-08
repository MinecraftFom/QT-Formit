// Code written by Fom477
// Copyright Fom477 2026

#include <api/hash.h>
#include <assets.h>

size_t CalculateLocationHash(const AssetsLocation Location)
{
    size_t Hash = 0;
    Hash = CombineHash(Hash, CalculateHash(Location.Parent));
    Hash = CombineHash(Hash, CalculateHash(Location.Category));
    Hash = CombineHash(Hash, CalculateHash(Location.Child));
    return Hash;
}
