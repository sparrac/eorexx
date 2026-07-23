cmake_minimum_required(VERSION 3.16)

project(
    eorexx
    VERSION 0.1.0
    DESCRIPTION "Enhanced Open Object Rexx CLI"
    LANGUAGES C CXX
)

#
# C++
#

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#
# Optional ooRexx installation root.
#
# Example:
#
#   cmake -DOREXX_HOME=/opt/ooRexx ..
#

set(OREXX_HOME ""
    CACHE PATH
    "Root directory of the ooRexx installation"
)

#
# Locate ooRexx
#

find_path(
    OREXX_INCLUDE_DIR
    NAMES oorexxapi.h
    HINTS
        ${OREXX_HOME}/include
    PATHS
        /usr/include
        /usr/local/include
)

find_library(
    OREXX_LIBRARY
    NAMES rexx
    HINTS
        ${OREXX_HOME}/lib
    PATHS
        /usr/lib
        /usr/local/lib
)

find_library(
    OREXXAPI_LIBRARY
    NAMES rexxapi
    HINTS
        ${OREXX_HOME}/lib
    PATHS
        /usr/lib
        /usr/local/lib
)

if (NOT OREXX_INCLUDE_DIR)
    message(FATAL_ERROR
        "Cannot find oorexxapi.h\n"
        "Specify -DOREXX_HOME=<installation directory> if needed."
    )
endif()

if (NOT OREXX_LIBRARY)
    message(FATAL_ERROR
        "Cannot find librexx\n"
        "Specify -DOREXX_HOME=<installation directory> if needed."
    )
endif()

if (NOT OREXXAPI_LIBRARY)
    message(FATAL_ERROR
        "Cannot find librexxapi"
    )
endif()

message(STATUS "ooRexx include : ${OREXX_INCLUDE_DIR}")
message(STATUS "ooRexx library : ${OREXX_LIBRARY}")

#
# Executable
#

add_executable(eorexx
    src/main.cpp
    src/CommandLine.cpp
    src/Help.cpp
    src/Version.cpp
    src/Interpreter.cpp
    src/Timer.cpp
)

#
# Headers
#

target_include_directories(eorexx
    PRIVATE
        src
        ${OREXX_INCLUDE_DIR}
)

#
# Link
#

target_link_libraries(eorexx
    PRIVATE
        ${OREXX_LIBRARY}
        ${OREXXAPI_LIBRARY}
)

#
# Warnings
#

if (MSVC)

    target_compile_options(eorexx PRIVATE
        /W4
    )

else()

    target_compile_options(eorexx PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

endif()

#
# Installation
#

install(
    TARGETS eorexx
    RUNTIME DESTINATION bin
)
