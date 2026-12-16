cmake_minimum_required(VERSION 3.16)
project(medicine_cabinet LANGUAGES CXX)

find_program(PG_CONFIG pg_config)
if(PG_CONFIG)
    execute_process(COMMAND "${PG_CONFIG}" --libdir
        OUTPUT_VARIABLE PG_LIBRARY_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
    execute_process(COMMAND "${PG_CONFIG}" --includedir
        OUTPUT_VARIABLE PG_INCLUDE_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
    list(APPEND CMAKE_LIBRARY_PATH "${PG_LIBRARY_DIR}")
    list(APPEND CMAKE_INCLUDE_PATH "${PG_INCLUDE_DIR}")
endif()
find_package(PostgreSQL REQUIRED)

find_path(FLTK_INCLUDE_DIR FL/Fl.H
    HINTS /opt/homebrew/opt/fltk@1.3 /usr/local/opt/fltk@1.3 PATH_SUFFIXES include)
find_library(FLTK_LIBRARY fltk
    HINTS /opt/homebrew/opt/fltk@1.3 /usr/local/opt/fltk@1.3 PATH_SUFFIXES lib)
if(NOT FLTK_INCLUDE_DIR OR NOT FLTK_LIBRARY)
    message(FATAL_ERROR "FLTK development headers and library are required")
endif()

add_executable(medicine_cabinet
    src/main.cpp
    src/cli/Menu.cpp
    src/gui/Window.cpp
    src/service/CabinetService.cpp
    src/repository/PostgresRepository.cpp
)
set_target_properties(medicine_cabinet PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
target_include_directories(medicine_cabinet PRIVATE src "${FLTK_INCLUDE_DIR}")
target_link_libraries(medicine_cabinet PRIVATE PostgreSQL::PostgreSQL "${FLTK_LIBRARY}")
