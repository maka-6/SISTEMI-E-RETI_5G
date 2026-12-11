cmake_minimum_required(VERSION 3.14)
project(crypto C)

set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(crypto
        main.c
        app.c
        widgets.c
        caesar.c
        vigenere.c
        stats.c
)
target_include_directories(crypto PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(crypto raylib)
if(UNIX)
    target_link_libraries(crypto m)
endif()

# copia text.txt accanto all'eseguibile, cosi' il programma lo trova
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/text.txt ${CMAKE_CURRENT_BINARY_DIR}/text.txt COPYONLY)
