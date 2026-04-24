cmake_minimum_required(VERSION 3.16)

project(TestTask LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TestTask main.cpp
    listNode.h
    listNode.cpp)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inlet.in
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

include(GNUInstallDirs)
install(TARGETS TestTask
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
