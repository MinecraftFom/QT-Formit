# FOrMit

A Qt6-based GitHub desktop client / repo manager, written in C (backend) and C++ (GUI). Work in progress.

[![CI](https://github.com/MinecraftFom/QT-Formit/actions/workflows/ci.yml/badge.svg)](https://github.com/MinecraftFom/QT-Formit/actions/workflows/ci.yml)

## Building

Requirements: CMake ≥ 3.28.3, a C23-capable C compiler, a C++20 compiler, Qt 6 (Core / Gui / Widgets), libcurl, json-c.

### Ubuntu 24.04 / Debian

```bash
sudo apt install build-essential cmake ninja-build \
     libcurl4-openssl-dev libjson-c-dev qt6-base-dev
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The built binary is `build/FOrMit`.

### Cloud build

Every push and PR is built on GitHub Actions (`.github/workflows/ci.yml`):
GCC and Clang, Release, on Ubuntu 24.04, and the resulting binary is uploaded
as a workflow artifact.

## OAuth credentials

`includes/git/secret.h` in the repository is a **placeholder stub**. The real
GitHub OAuth App ClientID / ClientSecret are intentionally not committed.
Before doing real GitHub logins, replace the placeholder strings in
`includes/git/secret.h` (or keep a private local copy) — see the note at the
top of that file.

## License

Currently none. See repository discussions.
