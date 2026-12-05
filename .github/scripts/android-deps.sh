#!/usr/bin/env bash
# Cross-compile static json-c / OpenSSL / curl for Android arm64 (API 23)
# on GitHub Actions, installing into "$RUNNER_TEMP/deps".
#
# Called from .github/workflows/apk.yml right before the qt-cmake configure
# step; the app then finds them via -DCMAKE_PREFIX_PATH / -DCMAKE_FIND_ROOT_PATH.
# Requires env: ANDROID_NDK_ROOT (set at workflow level), RUNNER_TEMP (runner).

set -euo pipefail

# --- Versions (pinned; re-verify download URLs when bumping) ---------------
JSONC_VERSION="0.18-20240915"     # github tag json-c-0.18-20240915
OPENSSL_VERSION="3.0.17"          # 3.0 LTS branch
CURL_VERSION="8.16.0"

API=23
ARCH=arm64-v8a
TRIPLET="aarch64-linux-android"

# --- Environment checks -----------------------------------------------------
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
[ -x "$TOOLCHAIN/bin/${TRIPLET}${API}-clang" ]   || fail "compiler not found: $TOOLCHAIN/bin/${TRIPLET}${API}-clang"
[ -x "$TOOLCHAIN/bin/${TRIPLET}${API}-clang++" ] || fail "compiler not found: $TOOLCHAIN/bin/${TRIPLET}${API}-clang++"
export PATH="$TOOLCHAIN/bin:$PATH"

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

# --- [1/3] json-c (no external dependencies) --------------------------------
# BUILD_SHARED_LIBS=OFF turns the (typeless) json-c target into a static
# library, so the exported target json-c::json-c is the static archive.
echo "=== [1/3] json-c $JSONC_VERSION ==="
fetch "https://github.com/json-c/json-c/archive/refs/tags/json-c-${JSONC_VERSION}.tar.gz" "$WORK/json-c.tar.gz"
unpack "$WORK/json-c.tar.gz" "$WORK/json-c-src"

run_logged "$WORK/json-c-config.log" cmake -G Ninja \
  -S "$WORK/json-c-src" -B "$WORK/json-c-build" \
  -DCMAKE_TOOLCHAIN_FILE="$NDK_TOOLCHAIN_FILE" \
  -DANDROID_ABI="$ARCH" -DANDROID_PLATFORM="android-${API}" \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$DEPS" \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF -DDISABLE_WERROR=ON \
  || fail "json-c: cmake configure failed (see log above)"
run_logged "$WORK/json-c-build.log" cmake --build "$WORK/json-c-build" --parallel \
  || fail "json-c: build failed (see log above)"
run_logged "$WORK/json-c-install.log" cmake --install "$WORK/json-c-build" \
  || fail "json-c: install failed (see log above)"
[ -f "$DEPS/lib/libjson-c.a" ] || fail "json-c: $DEPS/lib/libjson-c.a missing after install"
[ -f "$DEPS/lib/cmake/json-c/json-c-config.cmake" ] || fail "json-c: cmake config missing"
echo "json-c OK: $DEPS/lib/libjson-c.a"

# --- [2/3] OpenSSL (3.0 LTS, static; needs ANDROID_NDK_ROOT + perl) ---------
echo "=== [2/3] OpenSSL $OPENSSL_VERSION ==="
fetch "https://www.openssl.org/source/openssl-${OPENSSL_VERSION}.tar.gz" "$WORK/openssl.tar.gz"
unpack "$WORK/openssl.tar.gz" "$WORK/openssl-src"
mkdir -p "$WORK/openssl-build"

(
  cd "$WORK/openssl-build"
  run_logged "$WORK/openssl-config.log" \
    "$WORK/openssl-src/Configure" android-arm64 \
      -D__ANDROID_API__="${API}" \
      --prefix="$DEPS" --openssldir="$DEPS/ssl" \
      no-shared no-tests \
    || fail "OpenSSL: Configure failed (see log above)"
  run_logged "$WORK/openssl-build.log" make -j"$(nproc)" \
    || fail "OpenSSL: build failed (see log above)"
  run_logged "$WORK/openssl-install.log" make install_sw \
    || fail "OpenSSL: install failed (see log above)"
)
[ -f "$DEPS/lib/libssl.a" ] || fail "OpenSSL: $DEPS/lib/libssl.a missing after install"
[ -f "$DEPS/lib/libcrypto.a" ] || fail "OpenSSL: $DEPS/lib/libcrypto.a missing after install"
echo "OpenSSL OK: $DEPS/lib/libssl.a + $DEPS/lib/libcrypto.a"

# --- [3/3] curl (static, HTTPS through the OpenSSL above) -------------------
echo "=== [3/3] curl $CURL_VERSION ==="
fetch "https://curl.se/download/curl-${CURL_VERSION}.tar.gz" "$WORK/curl.tar.gz"
unpack "$WORK/curl.tar.gz" "$WORK/curl-src"

run_logged "$WORK/curl-config.log" cmake -G Ninja \
  -S "$WORK/curl-src" -B "$WORK/curl-build" \
  -DCMAKE_TOOLCHAIN_FILE="$NDK_TOOLCHAIN_FILE" \
  -DANDROID_ABI="$ARCH" -DANDROID_PLATFORM="android-${API}" \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$DEPS" \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DBUILD_SHARED_LIBS=OFF -DBUILD_STATIC_LIBS=ON \
  -DBUILD_CURL_EXE=OFF -DBUILD_TESTING=OFF -DBUILD_EXAMPLES=OFF \
  -DCURL_USE_OPENSSL=ON -DOPENSSL_ROOT_DIR="$DEPS" \
  -DCURL_USE_LIBSSH2=OFF -DUSE_LIBIDN2=OFF -DCURL_ZSTD=OFF -DCURL_BROTLI=OFF \
  -DCURL_DISABLE_LDAP=ON -DCURL_DISABLE_LDAPS=ON \
  -DCURL_DISABLE_FTP=ON -DCURL_DISABLE_TELNET=ON -DCURL_DISABLE_DICT=ON \
  -DCURL_DISABLE_GOPHER=ON -DCURL_DISABLE_TFTP=ON -DCURL_DISABLE_IMAP=ON \
  -DCURL_DISABLE_POP3=ON -DCURL_DISABLE_SMTP=ON -DCURL_DISABLE_RTSP=ON \
  -DCURL_DISABLE_SMB=ON -DCURL_DISABLE_MQTT=ON \
  || fail "curl: cmake configure failed (see log above)"
run_logged "$WORK/curl-build.log" cmake --build "$WORK/curl-build" --parallel \
  || fail "curl: build failed (see log above)"
run_logged "$WORK/curl-install.log" cmake --install "$WORK/curl-build" \
  || fail "curl: install failed (see log above)"
[ -f "$DEPS/lib/libcurl.a" ] || fail "curl: $DEPS/lib/libcurl.a missing after install"
[ -f "$DEPS/lib/cmake/CURL/CURLConfig.cmake" ] || fail "curl: cmake config missing"
echo "curl OK: $DEPS/lib/libcurl.a"

# --- Final self-check --------------------------------------------------------
echo "--- $DEPS/lib ---"
ls -la "$DEPS/lib"
echo "--- cmake config files ---"
find "$DEPS/lib/cmake" -maxdepth 2 -type f | sort
echo "=== Android native dependencies built OK (prefix: $DEPS) ==="
