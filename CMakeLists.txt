cmake_minimum_required(VERSION 3.15)
set(APP_VERSION "undefined" CACHE STRING "Application version string")
if(APP_VERSION MATCHES "^v")
    string(REPLACE "v" "" APP_VERSION "${APP_VERSION}")
    project(decrypter VERSION ${APP_VERSION} LANGUAGES CXX)
else()
    project(decrypter LANGUAGES CXX)
endif()
message(STATUS "project version set ${APP_VERSION}")

add_compile_definitions(CMAKE_BUILD)

set(CMAKE_BUILD_TYPE Release)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WINDOWS_RUB_INCLUDE "" CACHE PATH "Path to windowsRub include directory")
if(NOT WINDOWS_RUB_INCLUDE)
    message(FATAL_ERROR "windowsRub not configured. Set -DWINDOWS_RUB_INCLUDE=...")
endif()

set(CXXOPTS_ROOT "" CACHE PATH "Path to cxxopts root directory")
if(CXXOPTS_ROOT)
    message(STATUS "set cxxopts with CXXOPTS_ROOT = '${CXXOPTS_ROOT} .'")
    set(CXXOPTS_INCLUDE_DIRS ${CXXOPTS_ROOT}/include)
else()
    message(STATUS "CXXOPTS_ROOT not set, automatically finding cxxopts.")
    find_package(cxxopts CONFIG QUIET)
    if(cxxopts_FOUND)
        get_target_property(CXXOPTS_INCLUDE_DIRS cxxopts::cxxopts INTERFACE_INCLUDE_DIRECTORIES)
    else()
        message(FATAL_ERROR "cxxopts not configured. Set -DCXXOPTS_ROOT=...")
    endif()
endif()

set(JSONCPP_DIST "" CACHE PATH "Path to jsoncpp root directory")
if(NOT JSONCPP_DIST)
    message(FATAL ERROR "jsoncpp not configured, this project uses single-header mode dist. Set -DJSONCPP_DIST=...")
endif()

add_executable(decrypter src/decrypter.cpp
src/detectKey.cpp
src/crypt.cpp
src/file.cpp
${JSONCPP_DIST}/jsoncpp.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set_target_properties(decrypter PROPERTIES
        BUILD_RPATH "$ORIGIN/lib"
        INSTALL_RPATH "$ORIGIN/lib"
    )
    target_link_options(decrypter PRIVATE
        "-Wl,--disable-new-dtags"
    )
endif()

target_include_directories(decrypter PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${WINDOWS_RUB_INCLUDE}
    ${CXXOPTS_INCLUDE_DIRS}
    ${JSONCPP_DIST}
)
# target_link_libraries(decrypter PRIVATE
# )

if(DEFINED ENV{RUNNER_TEMP})
    set(COMPILER_TMP "$ENV{RUNNER_TEMP}/compiler_${PROJECT_NAME}" CACHE PATH "Path to compiler temp directory")
elseif(DEFINED ENV{TMP})
    set(COMPILER_TMP "$ENV{TMP}/compiler_${PROJECT_NAME}" CACHE PATH "Path to compiler temp directory")
elseif(DEFINED ENV{TEMP})
    set(COMPILER_TMP "$ENV{TEMP}/compiler_${PROJECT_NAME}" CACHE PATH "Path to compiler temp directory")
endif()
if(COMPILER_TMP)
    configure_file(
        src/compiler/version.h.in
        ${COMPILER_TMP}/version.h
        @ONLY
    )
    target_include_directories(decrypter PRIVATE
        ${COMPILER_TMP}
    )
endif()

if(MSVC)
    target_compile_options(decrypter PRIVATE /utf-8 /EHsc /W4 /permissive-)
    set_target_properties(decrypter PROPERTIES
        MSVC_RUNTIME_LIBRARY "MultiThreadedDLL"
    )
else()
    target_compile_options(decrypter PRIVATE -Wall -Wextra)
endif()

install(TARGETS decrypter
    RUNTIME DESTINATION .
)