cmake_minimum_required(VERSION 3.10)
project(propmgr)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(LIB_SRC src/property.cpp src/property.h src/manager.cpp src/manager.h)
add_library(propmgr SHARED ${LIB_SRC})
target_include_directories(propmgr PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(Test test/main.cpp)
target_link_libraries(Test PRIVATE propmgr)