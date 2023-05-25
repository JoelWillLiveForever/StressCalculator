cmake_minimum_required(VERSION 3.20)

project(StressCalculator
    VERSION 1.0.0.0
    LANGUAGES CXX
)

# CPP23 use
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# define _CRT_SECURE_NO_WARNING
add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

# all warnings as errors
# https://stackoverflow.com/questions/2368811/how-to-set-warning-level-in-cmake
# https://cmake.org/cmake/help/latest/command/add_compile_options.html
# if (MSVC)
#     # warning all warnings as errors
#     # add_compile_options(/Wall /WX)
#     add_compile_options(/W4 /WX)
# else()
#     # lots of warnings and all warnings as errors
#     add_compile_options(-Wall -Wextra -Wpedantic -Werror -Wno-deprecated -Wno-overlength-strings)
#     if (CMAKE_BUILD_TYPE MATCHES "^[Rr]elease")
#         # эти предупреждения возникают только в release версии, и относятся к системным заголовочным файлам
#         # их нужно выключить, иначе сборка GeneratorResearch не работает
#         add_compile_options(-Wno-stringop-overflow -Wno-array-bounds -Wno-restrict)
#     endif()
# endif()

# control where the static and shared libraries are built so that on windows
# we don't need to tinker with the path to run the executable
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

add_custom_target (AStyle SOURCES .astylerc)

# spdlog
find_package(spdlog CONFIG REQUIRED)

# search and load required libraries
set(Boost_NO_WARN_NEW_VERSIONS ON)

# # boost config
set(Boost_USE_STATIC_LIBS        ON)  # only find static libs
set(Boost_USE_DEBUG_LIBS         ON)  # ignore debug libs and
set(Boost_USE_RELEASE_LIBS       ON)  # only find release libs
set(Boost_USE_MULTITHREADED      ON)
# set(Boost_USE_STATIC_RUNTIME     OFF)

find_package(Boost 1.80.0 COMPONENTS program_options REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})

# connect math.lib in unix/linux systems
if (UNIX)
    # https://github.com/FXIhub/spsim/blob/master/cmake/Modules/FindMATH.cmake
    find_path(MATH_INCLUDE_DIR math.h)
    include_directories(${MATH_INCLUDE_DIR})

    set(MATH_NAMES ${MATH_NAMES} m)
    find_library(MATH_LIBRARY NAMES ${MATH_NAMES})
endif()

# program version as git commit hash (preprocessing version.h.in)
execute_process(
    COMMAND git rev-parse HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
message("-- Git commit hash: ${GIT_COMMIT_HASH}")

string(TIMESTAMP TODAY "%d%m%Y")
 
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version.h.in 
    ${CMAKE_CURRENT_BINARY_DIR}/version.h
)
include_directories(${PROJECT_BINARY_DIR})

# precompiled headers
add_custom_target(PrecompiledHeaders SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/stable.h
)

# CPP libraries
add_library(stress_calculator_static STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/logger.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/logger.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/stress_calculator.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stress_calculator.cpp
)
target_precompile_headers(stress_calculator_static PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/stable.h)

# add executables
add_executable(${CMAKE_PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)
target_link_libraries(${CMAKE_PROJECT_NAME}
    PRIVATE
    stress_calculator_static
    ${Boost_LIBRARIES}
    spdlog::spdlog
    spdlog::spdlog_header_only
)
target_precompile_headers(${CMAKE_PROJECT_NAME} REUSE_FROM stress_calculator_static)
