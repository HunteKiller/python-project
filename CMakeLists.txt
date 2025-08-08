cmake_minimum_required(VERSION 3.16)
project(SLAUCalc VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Try Qt6 first, then fall back to Qt5
find_package(Qt6 COMPONENTS Widgets QUIET)
if (Qt6_FOUND)
  set(QT_PACKAGE Qt6)
else()
  find_package(Qt5 COMPONENTS Widgets REQUIRED)
  set(QT_PACKAGE Qt5)
endif()

file(GLOB_RECURSE PROJECT_SOURCES
  CONFIGURE_DEPENDS
  src/*.cpp
  src/*.h
)

add_executable(SLAUCalc ${PROJECT_SOURCES})

target_include_directories(SLAUCalc PRIVATE src)

if (QT_PACKAGE STREQUAL "Qt6")
  target_link_libraries(SLAUCalc PRIVATE Qt6::Widgets)
else()
  target_link_libraries(SLAUCalc PRIVATE Qt5::Widgets)
endif()

# On macOS bundle setup (not used here, but harmless)
set_target_properties(SLAUCalc PROPERTIES
  MACOSX_BUNDLE_GUI_IDENTIFIER "org.example.slaucalc"
  MACOSX_BUNDLE TRUE
  WIN32_EXECUTABLE TRUE
)