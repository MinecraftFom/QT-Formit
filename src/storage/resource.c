// Code written by Fom477
// Copyright Fom477 2026 - 2027

#include <api/hash.h>
#include <resource.h>

size_t CalculateResourcePathHash(ResourcePath Path)
{
    size_t Hash = 0;
    Hash = CombineHash(Hash, CalculateHash(Path.Owner));
    Hash = CombineHash(Hash, CalculateHash(Path.Path));
    return Hash;
}