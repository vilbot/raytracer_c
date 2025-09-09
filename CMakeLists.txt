cmake_minimum_required(VERSION 3.10)

project(raytracer VERSION 1.0 LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Create directories if they don't exist
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/ppm)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/jpg)

# Automatically find all C source files in src/
file(GLOB_RECURSE SOURCES 
    "src/*.c"
)

# Automatically find all header files in src/
file(GLOB_RECURSE HEADERS 
    "src/*.h"
)

# Create the executable
add_executable(raytracer ${SOURCES} ${HEADERS})

# Include directories (so #include "header.h" works from anywhere)
target_include_directories(raytracer PRIVATE src)

# Compiler flags for better debugging and warnings
if(MSVC)
    target_compile_options(raytracer PRIVATE
        $<$<CONFIG:Debug>:/W4 /Zi>
        $<$<CONFIG:Release>:/O2 /DNDEBUG>
    )
else()
    target_compile_options(raytracer PRIVATE
        $<$<CONFIG:Debug>:-g -Wall -Wextra -pedantic>
        $<$<CONFIG:Release>:-O3 -DNDEBUG>
    )
    # Link math library (needed for math.h functions like sqrt on Unix)
    target_link_libraries(raytracer PRIVATE m)
endif()

# Optional: Print what files are being compiled (helpful for debugging)
message(STATUS "Source files found:")
foreach(source ${SOURCES})
    message(STATUS "  ${source}")
endforeach()

message(STATUS "Header files found:")
foreach(header ${HEADERS})
    message(STATUS "  ${header}")
endforeach()

# Optional: Set output directory for executable
set_target_properties(raytracer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
