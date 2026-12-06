#!/usr/bin/env bash
# Cross-compile static json-c / OpenSSL / curl for Android on GitHub Actions,
# one install prefix per ABI: "$RUNNER_TEMP/deps/<abi>".
#
# Called from .github/workflows/apk.yml before the qt-cmake configure step.
# Requires env: ANDROID_NDK_ROOT (set at workflow level), RUNNER_TEMP (runner),
# FORMIT_ABIS (optional, space-separated ABI list; defaults to all 4).
#
# The consumer side is CMakeLists.txt: when FORMIT_DEPS is set it prepends
# "$FORMIT_DEPS/$ANDROID_ABI" to CMAKE_PREFIX_PATH (the workflow exports
# FORMIT_DEPS="$RUNNER_TEMP/deps" via $GITHUB_ENV).
#
# NDK toolchain quirk (verified on a real runner): the NDK android.toolchain
# redirects find_library/find_path to its sysroot (CMAKE_FIND_ROOT_PATH +
# MODE ONLY), which strips OPENSSL_ROOT_DIR hints pointing outside the
# sysroot. We therefore inject a hook file via CMAKE_PROJECT_INCLUDE: it is
# processed after project() and thus after the toolchain file, so it can
# append our prefix to CMAKE_FIND_ROOT_PATH and relax the modes. Command-line
# -DCMAKE_FIND_ROOT_PATH is NOT reliable here: the toolchain may shadow it.

set -euo pipefail

# --- Versions (pinned; re-verify download URLs when bumping) ----------------
JSONC_VERSION="0.18-20240915"     # github tag json-c-0.18-20240915
OPENSSL_VERSION="3.0.17"          # 3.0 LTS branch
CURL_VERSION="8.16.0"

API=23

# --- Environment checks ------------------------------------------------------
fail() { echo "::error::$*" >&2; exit 1; }

: "${RUNNER_TEMP:?RUNNER_TEMP is not set}"
: "${ANDROID_NDK_ROOT:?ANDROID_NDK_ROOT is not set (set at workflow level)}"
[ -d "$ANDROID_NDK_ROOT" ] || fail "NDK not found at $ANDROID_NDK_ROOT"

for tool in curl tar cmake ninja make perl; do
  command -v "$tool" > /dev/null || fail "required tool not on PATH: $tool"
done

DEPS="$RUNNER_TEMP/deps"
WORK="$RUNNER_TEMP/deps-work"
mkdir -p "$DEPS" "$WORK"

TOOLCHAIN="$ANDROID_NDK_ROOT/toolchains/llvm/prebuilt/linux-x86_64"
NDK_TOOLCHAIN_FILE="$ANDROID_NDK_ROOT/build/cmake/android.toolchain.cmake"
[ -f "$NDK_TOOLCHAIN_FILE" ] || fail "NDK cmake toolchain not found: $NDK_TOOLCHAIN_FILE"
export PATH="$TOOLCHAIN/bin:$PATH"

# ABI -> (OpenSSL Configure target, clang wrapper prefix)
abi_openssl_target() {
  case "$1" in
    arm64-v8a)   echo "android-arm64"   ;;
    armeabi-v7a) echo "android-arm"     ;;
    x86_64)      echo "android-x86_64"  ;;
    x86)         echo "android-x86"     ;;
    *) fail "unsupported ABI: $1" ;;
  esac
}
abi_triplet() {
  case "$1" in
    arm64-v8a)   echo "aarch64-linux-android"        ;;
    armeabi-v7a) echo "armv7a-linux-androideabi"     ;;
    x86_64)      echo "x86_64-linux-android"         ;;
    x86)         echo "i686-linux-android"           ;;
    *) fail "unsupported ABI: $1" ;;
  esac
}

fetch() { # fetch <url> <dest>
  echo ">> downloading $1"
  curl -fL --retry 3 --retry-delay 5 --connect-timeout 30 -o "$2" "$1" \
    || fail "download failed: $1"
}

unpack() { # unpack <tarball> <dir> (strips the versioned top-level dir)
  rm -rf "$2" && mkdir -p "$2"
  tar -xzf "$1" -C "$2" --strip-components=1
}

run_logged() { # run_logged <log> <cmd...>; print tail of <log> on failure
  local log="$1"; shift
  if "$@" > "$log" 2>&1; then return 0; fi
  echo "----- last 60 lines of $log -----" >&2
  tail -n 60 "$log" >&2
  return 1
}

# --- Sources: download once, build per-ABI -----------------------------------
echo "=== Downloading sources ==="
fetch "https://github.com/json-c/json-c/archive/refs/tags/json-c-${JSONC_VERSION}.tar.gz" "$WORK/json-c.tar.gz"
fetch "https://www.openssl.org/source/openssl-${OPENSSL_VERSION}.tar.gz" "$WORK/openssl.tar.gz"
fetch "https://curl.se/download/curl-${CURL_VERSION}.tar.gz" "$WORK/curl.tar.gz"
unpack "$WORK/json-c.tar.gz"   "$WORK/json-c-src"
unpack "$WORK/openssl.tar.gz"  "$WORK/openssl-src"
unpack "$WORK/curl.tar.gz"     "$WORK/curl-src"

# --- Hook: fix NDK find redirection (runs after project(), post-toolchain) ---
cat > "$WORK/find-root-hook.cmake" <<'EOF'
list(APPEND CMAKE_FIND_ROOT_PATH "$ENV{FORMIT_DEPS_DIR}"
     "$ENV{ANDROID_NDK_ROOT}/toolchains/llvm/prebuilt/linux-x86_64/sysroot")
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE BOTH)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY BOTH)
EOF

# --- Per-ABI builds -----------------------------------------------------------
for abi in ${FORMIT_ABIS:-arm64-v8a armeabi-v7a x86_64 x86}; do
  prefix="$DEPS/$abi"
  triplet="$(abi_triplet "$abi")"
  clang="$TOOLCHAIN/bin/${triplet}${API}-clang"
  clangxx="$TOOLCHAIN/bin/${triplet}${API}-clang++"
  [ -x "$clang" ]   || fail "compiler not found: $clang"
  [ -x "$clangxx" ] || fail "compiler not found: $clangxx"
  export FORMIT_DEPS_DIR="$prefix"

  echo "=== [$abi] [1/3] json-c $JSONC_VERSION ==="
  run_logged "$WORK/${abi}-json-c-config.log" cmake -G Ninja \
    -S "$WORK/json-c-src" -B "$WORK/${abi}-json-c-build" \
    -DCMAKE_TOOLCHAIN_FILE="$NDK_TOOLCHAIN_FILE" \
    -DCMAKE_PROJECT_INCLUDE="$WORK/find-root-hook.cmake" \
    -DANDROID_ABI="$abi" -DANDROID_PLATFORM="android-${API}" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF -DDISABLE_WERROR=ON \
    || fail "[$abi] json-c: cmake configure failed (see log above)"
  run_logged "$WORK/${abi}-json-c-build.log" cmake --build "$WORK/${abi}-json-c-build" --parallel \
    || fail "[$abi] json-c: build failed (see log above)"
  run_logged "$WORK/${abi}-json-c-install.log" cmake --install "$WORK/${abi}-json-c-build" \
    || fail "[$abi] json-c: install failed (see log above)"
  [ -f "$prefix/lib/libjson-c.a" ] || fail "[$abi] json-c: $prefix/lib/libjson-c.a missing"
  [ -f "$prefix/lib/cmake/json-c/json-c-config.cmake" ] || fail "[$abi] json-c: cmake config missing"

  echo "=== [$abi] [2/3] OpenSSL $OPENSSL_VERSION ==="
  mkdir -p "$WORK/${abi}-openssl-build"
  (
    cd "$WORK/${abi}-openssl-build"
    run_logged "$WORK/${abi}-openssl-config.log" \
      "$WORK/openssl-src/Configure" "$(abi_openssl_target "$abi")" \
        -D__ANDROID_API__="${API}" \
        --prefix="$prefix" --openssldir="$prefix/ssl" \
        no-shared no-tests \
      || fail "[$abi] OpenSSL: Configure failed (see log above)"
    run_logged "$WORK/${abi}-openssl-build.log" make -j"$(nproc)" \
      || fail "[$abi] OpenSSL: build failed (see log above)"
    run_logged "$WORK/${abi}-openssl-install.log" make install_sw \
      || fail "[$abi] OpenSSL: install failed (see log above)"
  )
  [ -f "$prefix/lib/libssl.a" ]    || fail "[$abi] OpenSSL: $prefix/lib/libssl.a missing"
  [ -f "$prefix/lib/libcrypto.a" ] || fail "[$abi] OpenSSL: $prefix/lib/libcrypto.a missing"

  echo "=== [$abi] [3/3] curl $CURL_VERSION ==="
  run_logged "$WORK/${abi}-curl-config.log" cmake -G Ninja \
    -S "$WORK/curl-src" -B "$WORK/${abi}-curl-build" \
    -DCMAKE_TOOLCHAIN_FILE="$NDK_TOOLCHAIN_FILE" \
    -DCMAKE_PROJECT_INCLUDE="$WORK/find-root-hook.cmake" \
    -DANDROID_ABI="$abi" -DANDROID_PLATFORM="android-${API}" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DBUILD_SHARED_LIBS=OFF -DBUILD_STATIC_LIBS=ON \
    -DBUILD_CURL_EXE=OFF -DBUILD_TESTING=OFF -DBUILD_EXAMPLES=OFF \
    -DCURL_USE_OPENSSL=ON -DOPENSSL_ROOT_DIR="$prefix" \
    -DCURL_USE_LIBSSH2=OFF -DCURL_USE_LIBPSL=OFF \
    -DUSE_LIBIDN2=OFF -DCURL_ZSTD=OFF -DCURL_BROTLI=OFF \
    -DCURL_DISABLE_LDAP=ON -DCURL_DISABLE_LDAPS=ON \
    -DCURL_DISABLE_FTP=ON -DCURL_DISABLE_TELNET=ON -DCURL_DISABLE_DICT=ON \
    -DCURL_DISABLE_GOPHER=ON -DCURL_DISABLE_TFTP=ON -DCURL_DISABLE_IMAP=ON \
    -DCURL_DISABLE_POP3=ON -DCURL_DISABLE_SMTP=ON -DCURL_DISABLE_RTSP=ON \
    -DCURL_DISABLE_SMB=ON -DCURL_DISABLE_MQTT=ON \
    || fail "[$abi] curl: cmake configure failed (see log above)"
  run_logged "$WORK/${abi}-curl-build.log" cmake --build "$WORK/${abi}-curl-build" --parallel \
    || fail "[$abi] curl: build failed (see log above)"
  run_logged "$WORK/${abi}-curl-install.log" cmake --install "$WORK/${abi}-curl-build" \
    || fail "[$abi] curl: install failed (see log above)"
  [ -f "$prefix/lib/libcurl.a" ] || fail "[$abi] curl: $prefix/lib/libcurl.a missing"
  [ -f "$prefix/lib/cmake/CURL/CURLConfig.cmake" ] || fail "[$abi] curl: cmake config missing"

  echo "[$abi] OK: $(find "$prefix/lib" -maxdepth 1 -name '*.a' -printf '%f ')"
done

# --- Final self-check ---------------------------------------------------------
echo "--- $DEPS layout ---"
find "$DEPS" -maxdepth 2 -type d | sort
echo "--- static archives ---"
find "$DEPS" -name '*.a' | sort
echo "--- cmake config files ---"
find "$DEPS" -path '*/lib/cmake/*' -name '*config.cmake' | sort
echo "=== Android native dependencies built OK (per-ABI under $DEPS) ==="
