cmake_minimum_required(VERSION 3.10)
set(CMAKE_TOOLCHAIN_FILE "/root/otherProject/vcpkg/scripts/buildsystems/vcpkg.cmake")

project(playground)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(Boost REQUIRED COMPONENTS system filesystem thread)
find_package(jsoncpp REQUIRED)



add_subdirectory(gate_server)

