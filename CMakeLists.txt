cmake_minimum_required(VERSION 4.3)

project(OMNIx64_Inspector)
set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 COMPONENTS REQUIRED Core Gui Widgets)
set(CMAKE_AUTOMOC ON)

add_subdirectory(gui/widget/QHexView)

set(SOURCES OmniInspector.cpp
            OmniInspector.hpp
            gui/HomeScreen.cpp
            gui/HomeScreen.hpp
            gui/CoffInspector.cpp
            gui/CoffInspector.hpp
            gui/widget/PropListWidget.cpp
            gui/widget/PropListWidget.hpp
            gui/widget/ObjListWidget.cpp
            gui/widget/ObjListWidget.hpp
            parse/coff.cpp
            parse/coff.hpp)
add_executable(omniInspector ${SOURCES})
target_include_directories(omniInspector PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(omniInspector Qt6::Core Qt6::Gui Qt6::Widgets QHexView)
