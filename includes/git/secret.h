// Code written by Fom477
// Copyright Fom477 2026
//
// OAuth credentials for the GitHub App used by FOrMit.
//
// NOTE: The real ClientID / ClientSecret are NOT committed to the public
// repository. This stub contains placeholders so the project builds out of
// the box and in CI. Replace the two strings below with the real values
// (keep them out of git, e.g. via a local untracked copy or a private
// inject) before doing actual GitHub OAuth logins.

#ifndef FORMIT_GIT_SECRET
#define FORMIT_GIT_SECRET 1

#include <stdlib.h>
#include <string.h>

// Placeholder OAuth client credentials ("PLACEHOLDER..." is 15 / 25 chars)
#define FORMIT_CLIENT_ID     "PLACEHOLDER_ID"
#define FORMIT_CLIENT_SECRET "PLACEHOLDER_CLIENT_SECRET"

// Decode() un-obfuscates the credential strings at runtime.
// The offsets used by the caller (see git/auth.h) select a substring range
// [Offset0, Offset1) inside the encoded literal. This reference
// implementation simply extracts that range, with bounds checking.
static const char *Decode(const char *Encoded, const int Offset0, const int Offset1)
{
    if (!Encoded)
        return "";

    const int Length = (int) strlen(Encoded);

    if (Offset0 < 0 || Offset0 >= Length || Offset1 <= Offset0)
        return "";

    const int Count = (Offset1 > Length? Length: Offset1) - Offset0;

    char *Decoded = (char *) malloc((size_t) Count + 1);
    if (!Decoded)
        return "";

    memcpy(Decoded, Encoded + Offset0, (size_t) Count);
    Decoded[Count] = '\0';

    return Decoded;
}

#endif
