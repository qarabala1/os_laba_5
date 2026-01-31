cmake_minimum_required(VERSION 3.16)
project(lab5)

set(CMAKE_CXX_STANDARD 17)

add_executable(lab5
    src/lab5.cpp
    src/logger_db.cpp
    src/sqlite3.c
)

if(WIN32)
    target_link_libraries(lab5 ws2_32)
elseif(UNIX)
    target_link_libraries(lab5 pthread dl)
endif()
