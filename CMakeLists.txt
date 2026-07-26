cmake_minimum_required(VERSION 4.1)
project(RSA_Video_Encryption)

set(CMAKE_CXX_STANDARD 20)

add_executable(RSA_Video_Encryption
        main.cpp
)

find_package(PkgConfig REQUIRED)

pkg_check_modules(FFMPEG REQUIRED
        libavformat
        libavcodec
        libavutil
        libswresample
        libswscale
)

target_include_directories(RSA_Video_Encryption PRIVATE ${FFMPEG_INCLUDE_DIRS})
target_link_directories(RSA_Video_Encryption PRIVATE ${FFMPEG_LIBRARY_DIRS})
target_link_libraries(RSA_Video_Encryption PRIVATE ${FFMPEG_LIBRARIES})