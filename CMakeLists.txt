cmake_minimum_required(VERSION 3.20)
project(aoc_c C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(
    GLOB DAY_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/[0-9][0-9][0-9][0-9]/day*.c"
)

foreach(src_file IN LISTS DAY_SOURCES)
    file(RELATIVE_PATH rel_path "${CMAKE_CURRENT_SOURCE_DIR}" "${src_file}")
    # rel_path becomes something like: 2026/day01.c
    string(
        REGEX REPLACE "^([0-9][0-9][0-9][0-9])/(day[^/]+)\\.c$"
        "\\1"
        year
        "${rel_path}"
    )
    string(
        REGEX REPLACE "^([0-9][0-9][0-9][0-9])/(day[^/]+)\\.c$"
        "\\2"
        day
        "${rel_path}"
    )
    set(target_name "${year}_${day}")

    add_executable("${target_name}" "${src_file}")
    target_include_directories(
        "${target_name}"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/common"
    )

    target_compile_definitions(
        "${target_name}"
        PRIVATE
            AOC_INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/${year}/inputs/${day}.txt"
            AOC_EXAMPLE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/${year}/examples/${day}.txt"
    )

    if(UNIX)
        target_compile_options(
            "${target_name}"
            PRIVATE -Wall -Wextra -Wpedantic
        )
        if(CMAKE_BUILD_TYPE STREQUAL "Debug")
            target_compile_options(
                "${target_name}"
                PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer
            )
            target_link_options(
                "${target_name}"
                PRIVATE -fsanitize=address,undefined
            )
        endif()
    elseif(MSVC)
        target_compile_options("${target_name}" PRIVATE /W4)
    endif()
endforeach()
