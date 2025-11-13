cmake_minimum_required(VERSION 3.16)
project(Balista LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Используем Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets PrintSupport)

set(SOURCES
    main.cpp
    widget.cpp
    qcustomplot.cpp
)

set(HEADERS
    widget.h
    qcustomplot.h
)




add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} )

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport)
