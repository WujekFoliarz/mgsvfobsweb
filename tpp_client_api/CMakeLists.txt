cmake_minimum_required(VERSION 3.20)

project(tppclientapi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_library(${PROJECT_NAME} STATIC ${MY_SOURCES})

include(FetchContent)
set(ZLIB_COMPAT ON CACHE BOOL "" FORCE)        
set(ZLIB_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(WITH_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(zlib-ng
    GIT_REPOSITORY https://github.com/zlib-ng/zlib-ng.git
    GIT_TAG 2.3.3)                              
FetchContent_MakeAvailable(zlib-ng)

find_package(Threads REQUIRED)
set(CPR_CURL_USE_LIBPSL false)
set(CPR_USE_SYSTEM_CURL ON CACHE BOOL "Use the system libcurl" FORCE)
set(BASE64_ENABLE_TESTING OFF CACHE BOOL "Build base64 test executables" FORCE)
add_subdirectory(thirdparty/base64)
add_subdirectory(thirdparty/cpr)
if(NOT TARGET nlohmann_json::nlohmann_json) 
add_subdirectory(thirdparty/json) 
endif()
add_subdirectory(thirdparty/Blowfish)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME}
    PUBLIC blowfish
    PRIVATE nlohmann_json::nlohmann_json cpr base64 zlibstatic Threads::Threads)
target_include_directories(${PROJECT_NAME} PRIVATE ${zlib-ng_SOURCE_DIR} ${zlib-ng_BINARY_DIR})