cmake_minimum_required(VERSION 3.16)
project(ReportBuilder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(report_builder
  main.cpp
  ui/mainWindow.cpp
  core/report.cpp
  builders/htmlReportBuilder.cpp
  builders/reportDirector.cpp
  elements/textElement.cpp
  elements/tableElement.cpp
  elements/imageElement.cpp
  elements/chartElement.cpp
  elements/codeElement.cpp
)

target_include_directories(report_builder PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(report_builder PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(MSVC)
  target_compile_options(report_builder PRIVATE /utf-8 /W4)
else()
  target_compile_options(report_builder PRIVATE -Wall -Wextra -Wpedantic)
endif()
