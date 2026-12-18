cmake_minimum_required(VERSION 3.20)

project(tppfobswebserver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# --- sqlpp23 Options ---
set(BUILD_SQLITE3_CONNECTOR ON)
# ---                 ---

add_subdirectory(thirdparty/cpp-httplib)
if(NOT TARGET nlohmann_json::nlohmann_json) 
add_subdirectory(thirdparty/json) 
endif()
add_subdirectory(thirdparty/sqlpp23)
add_subdirectory(../tpp_client_api ../tpp_client_api)
add_executable(${PROJECT_NAME} ${MY_SOURCES})

add_custom_target(copy_web_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/res"
        "${CMAKE_CURRENT_BINARY_DIR}/res"
)
add_dependencies(${PROJECT_NAME} copy_web_resources)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME} PRIVATE
    tppclientapi
    zlibstatic
    httplib
    nlohmann_json::nlohmann_json
    sqlpp23::core
    sqlpp23::sqlite3
    cpr
)
