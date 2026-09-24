cmake_minimum_required(VERSION 4.3)

project(OMNIx64_Inspector)
set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 COMPONENTS REQUIRED Gui Widgets)
set(CMAKE_AUTOMOC ON)

set(SOURCES OmniInspector.cpp
            OmniInspector.hpp
            gui/HomeScreen.cpp
            gui/HomeScreen.hpp)
add_executable(OMNIx64_Inspector ${SOURCES})
target_include_directories(OMNIx64_Inspector PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(OMNIx64_Inspector Qt6::Gui Qt6::Widgets)
