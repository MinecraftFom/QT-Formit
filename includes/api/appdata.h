// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_API_APPDATA
#define FORMIT_API_APPDATA 1

// Per-user application data directory: $HOME/.formit (mode 0700).
// The returned directory fd feeds the storage layer (PATH("github/user.json")
// resolves relative to it).

#ifdef __cplusplus
extern "C" int  OpenAppDataDir (void);
extern "C" void CloseAppDataDir(int FD);
extern "C" int  RemoveStoredAuth(void); // Deletes github/user.json, 0 on success
#else
int  OpenAppDataDir (void);
void CloseAppDataDir(int FD);
int  RemoveStoredAuth(void);
#endif

#endif
