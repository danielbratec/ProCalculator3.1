cmake_minimum_required(VERSION 3.5)
project(CalculatorProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GSL REQUIRED gsl)

set(SOURCES
    main.cpp
    CalculatorWindow.cpp
    CalculatorWindow.h
)

add_executable(calculator ${SOURCES})

target_link_libraries(calculator PRIVATE 
    Qt5::Widgets 
    ${GSL_LIBRARIES}
)

target_include_directories(calculator PRIVATE 
    ${GSL_INCLUDE_DIRS}
)
