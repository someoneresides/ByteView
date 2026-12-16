cmake_minimum_required(VERSION 3.16)
project(ByteView VERSION 0.1.0 LANGUAGES C)

add_executable(byteview src/main.c)
target_compile_features(byteview PRIVATE c_std_11)

if(MSVC)
    target_compile_options(byteview PRIVATE /W4)
else()
    target_compile_options(byteview PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

install(TARGETS byteview RUNTIME DESTINATION bin)
