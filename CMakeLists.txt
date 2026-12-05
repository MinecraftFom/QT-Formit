cmake_minimum_required(VERSION 3.28.3)
project(FOrMit LANGUAGES C CXX)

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