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
if(CMAKE_C_STANDARD EQUAL 99)
  set(STD_YEAR 1999)
else()
  math(EXPR STD_YEAR "2000 + ${CMAKE_C_STANDARD}")
endif()

# target_include_directories(app PRIVATE
#     "${CMAKE_CURRENT_SOURCE_DIR}/include"
# )

# Enable testing via CTest
# enable_testing()
# add_test(NAME basic_run COMMAND app)

target_link_libraries(app PRIVATE m)
target_compile_definitions(app PRIVATE STD_REQUIRED_C_VER=${STD_YEAR})

if(MSVC)
    target_compile_definitions(app PRIVATE STD_QUIET)
    target_compile_options(app PRIVATE
      /W4 /WX
      /Zc:__STDC__
      /Zc:preprocessor
      /experimental:c11atomics
    )
else()
    target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
