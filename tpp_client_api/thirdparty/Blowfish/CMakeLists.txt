project(blowfish LANGUAGES CXX)
file(GLOB SOURCE_FILES_BLOWFISH *.cpp
)
add_library (blowfish STATIC ${SOURCE_FILES_BLOWFISH})
target_include_directories(blowfish PUBLIC "")