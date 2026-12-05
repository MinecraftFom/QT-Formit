cmake_minimum_required(VERSION 3.28.3)
project(FOrMit LANGUAGES C CXX)

# --- Android: per-ABI prebuilt deps + multi-ABI APK selection ---------------
# No-ops for desktop builds and when the workflow env vars are absent.
#   FORMIT_DEPS    dir with one deps/<abi>/ prefix per ABI, produced by
#                  .github/scripts/android-deps.sh (exported via $GITHUB_ENV,
#                  so the Qt multi-ABI sub-configures see it at build time)
#   FORMIT_QT_ABIS semicolon list, e.g. "arm64-v8a;armeabi-v7a;x86_64;x86",
#                  for the universal APK (single-ABI builds leave it unset)
if(ANDROID)
    if(DEFINED ENV{FORMIT_DEPS})
        set(FORMIT_DEPS_DIR "$ENV{FORMIT_DEPS}/${ANDROID_ABI}")
        list(PREPEND CMAKE_PREFIX_PATH "${FORMIT_DEPS_DIR}")
        list(APPEND CMAKE_FIND_ROOT_PATH "${FORMIT_DEPS_DIR}")
        if(DEFINED ENV{ANDROID_NDK_ROOT})
            list(APPEND CMAKE_FIND_ROOT_PATH
                "$ENV{ANDROID_NDK_ROOT}/toolchains/llvm/prebuilt/linux-x86_64/sysroot")
        endif()
        # CURLConfig.cmake runs find_dependency(OpenSSL); point it at this
        # ABI's static OpenSSL. FORCE beats any inherited cache value.
        set(OPENSSL_ROOT_DIR "${FORMIT_DEPS_DIR}" CACHE PATH
            "Prebuilt json-c/OpenSSL/curl prefix for ${ANDROID_ABI}" FORCE)
    endif()
    if(DEFINED ENV{FORMIT_QT_ABIS})
        # Must happen before qt6_add_executable (Qt6AndroidMacros.cmake
        # reads the QT_ANDROID_ABIS variable, not the target property).
        set(QT_ANDROID_ABIS "$ENV{FORMIT_QT_ABIS}")
    endif()
endif()

include(cmake/CMakeConfiguration.cmake)
include(cmake/CMakeDependencies.cmake)
include(cmake/CMakeFindFiles.cmake)

if(ANDROID)
    qt_add_executable(FOrMit ${C_FILES} ${CXX_FILES} ${H_FILES})
else()
    add_executable(FOrMit ${C_FILES} ${CXX_FILES} ${H_FILES})
endif()

include(cmake/CMakeBuildScripts.cmake)
include(cmake/CMakeLinks.cmake)