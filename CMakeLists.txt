cmake_minimum_required(VERSION 4.0)

project(toolkit
    VERSION         "0.0.1.1"
    DESCRIPTION     "custom widget toolkit"
    HOMEPAGE_URL    "https://codeberg.org/printfdebugging/toolkit"
    LANGUAGES       "C"
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)
set(PROJECT_ASSETS_DIR "${PROJECT_NAME}/assets/")
set(APPLICATION "executable")

# libraries
add_subdirectory(cmake/stb)

# source
add_executable(${APPLICATION}
    source/main.c
    source/element.c
    source/button.c
    source/label.c
    source/panel.c
    source/platform.c
    source/rectangle.c
)

target_include_directories(${APPLICATION}
    PUBLIC include
)

target_link_libraries(${APPLICATION} PUBLIC
    m
    stb
    X11
)

target_compile_definitions(${APPLICATION} PRIVATE
    GLFW_INCLUDE_NONE
    $<IF:$<CONFIG:Debug>,-DDEBUG_BUILD,-DRELEASE_BUILD>
    ASSETS_DIR="$<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/assets/>$<INSTALL_INTERFACE:${CMAKE_INSTALL_FULL_DATAROOTDIR}/${PROJECT_ASSETS_DIR}>"
)

install(
    TARGETS ${APPLICATION}
    EXPORT  ${APPLICATION}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/assets"
    DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME}"
)
