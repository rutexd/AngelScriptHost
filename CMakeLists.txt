cmake_minimum_required(VERSION 3.10)
project(AngelScriptHost CXX)

# Automatically pull AngelScript SDK from GitHub
include(FetchContent)

FetchContent_Declare(
    angelscript_mirror
    GIT_REPOSITORY https://github.com/codecat/angelscript-mirror.git
    GIT_TAG master
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/sdk/angelscript
)
FetchContent_MakeAvailable(angelscript_mirror)

set(ANGELSCRIPT_SDK_DIR "${angelscript_mirror_SOURCE_DIR}/sdk" CACHE PATH "Path to the AngelScript SDK directory")

set(ANGELSCRIPT_INCLUDE_DIR_SUFFIX "angelscript/include")
set(ANGELSCRIPT_ADDON_BUILDER_DIR_SUFFIX "add_on/scriptbuilder")
set(ANGELSCRIPT_ADDON_STDSTRING_DIR_SUFFIX "add_on/scriptstdstring")
set(ANGELSCRIPT_LIB_DIR_SUFFIX "angelscript/lib")

set(ANGELSCRIPT_LIB_NAME "angelscript64")
set(ANGELSCRIPT_SCRIPT_NAME "hello.as")

if(NOT EXISTS "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_INCLUDE_DIR_SUFFIX}/angelscript.h")
    message(FATAL_ERROR "AngelScript SDK not found at ${ANGELSCRIPT_SDK_DIR}?")
endif()

# Angelscript addons
include_directories(
    "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_INCLUDE_DIR_SUFFIX}"
    "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_ADDON_BUILDER_DIR_SUFFIX}"
    "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_ADDON_STDSTRING_DIR_SUFFIX}"
)

set(ANGELSCRIPT_ADDONS_SOURCES
    "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_ADDON_BUILDER_DIR_SUFFIX}/scriptbuilder.cpp"
    "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_ADDON_STDSTRING_DIR_SUFFIX}/scriptstdstring.cpp"
)

find_library(ANGELSCRIPT_LIBRARY
    NAMES ${ANGELSCRIPT_LIB_NAME}
    PATHS "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_LIB_DIR_SUFFIX}"
    NO_DEFAULT_PATH
)

if(NOT ANGELSCRIPT_LIBRARY)
    message(FATAL_ERROR "AngelScript library (angelscript64.lib) not found. Is it built correctly?")
endif()

add_executable(AngelScriptHost src/main.cpp ${ANGELSCRIPT_ADDONS_SOURCES})

target_link_libraries(AngelScriptHost ${ANGELSCRIPT_LIBRARY})

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/scripts")

add_custom_command(
    TARGET AngelScriptHost POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:AngelScriptHost>"
            "${CMAKE_SOURCE_DIR}/bin/AngelScriptHost.exe"
    COMMENT "Copying executable to bin directory"
)

add_custom_command(
    TARGET AngelScriptHost POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/scripts/${ANGELSCRIPT_SCRIPT_NAME}"
            "${CMAKE_SOURCE_DIR}/bin/scripts/${ANGELSCRIPT_SCRIPT_NAME}"
    COMMENT "Copying script to bin/scripts directory"
)

add_custom_command(
    TARGET AngelScriptHost POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ANGELSCRIPT_SDK_DIR}/${ANGELSCRIPT_LIB_DIR_SUFFIX}/${ANGELSCRIPT_LIB_NAME}.dll"
            "${CMAKE_SOURCE_DIR}/bin/${ANGELSCRIPT_LIB_NAME}.dll"
    COMMENT "Copying AngelScript DLL to bin directory"
)



