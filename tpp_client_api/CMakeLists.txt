cmake_minimum_required(VERSION 3.20)

project(tppclientapi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_library(${PROJECT_NAME} STATIC ${MY_SOURCES})

find_package(ZLIB REQUIRED)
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
target_link_libraries(${PROJECT_NAME} PUBLIC blowfish PRIVATE nlohmann_json::nlohmann_json cpr base64 ZLIB::ZLIB Threads::Threads)