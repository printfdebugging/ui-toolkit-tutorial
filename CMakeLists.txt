cmake_minimum_required(VERSION 4.0)

project(notes
    VERSION         "0.0.1.1"
    DESCRIPTION     "notes"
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
    source/element.c
    source/platform.c
    source/rectangle.c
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
