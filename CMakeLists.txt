cmake_minimum_required(VERSION 3.21)

project(histogram LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_executable(app ${SOURCES})

# target_include_directories(app PRIVATE
#     "${CMAKE_CURRENT_SOURCE_DIR}/include"
# )

# Enable testing via CTest
# enable_testing()
# add_test(NAME basic_run COMMAND app)

if(MSVC)
    target_compile_options(app PRIVATE
      /W4 /WX
      /Zc:__STDC__
      /Zc:preprocessor
      # /experimental:c11atomics
    )
else()
    target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
