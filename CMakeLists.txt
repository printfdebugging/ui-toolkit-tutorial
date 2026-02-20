cmake_minimum_required(VERSION 4.0)

project(betterNotepad
    VERSION         "0.0.1.1"
    DESCRIPTION     "Physical notebook like notes on the terminal"
    HOMEPAGE_URL    "https://codeberg.org/printfdebugging/notes"
    LANGUAGES       "C"
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)
set(APPLICATION "executable")

# source
add_executable(${APPLICATION}
    source/main.c
    source/helpers.c
    source/platform.c
)

# target_compile_options(${APPLICATION} PUBLIC
#     -fsanitize=address
# )

target_include_directories(${APPLICATION}
    PUBLIC include
)

target_link_libraries(${APPLICATION} PUBLIC
    m
    X11
)
