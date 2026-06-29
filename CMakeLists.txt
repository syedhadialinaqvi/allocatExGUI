cmake_minimum_required(VERSION 3.16)
project(ExamSeating VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    main.cpp
)

set(HEADERS
    seating.h
    logindialog.h
    roomspanel.h
    classespanel.h
    invigilatorspanel.h
    seatingpanel.h
    mainwindow.h
)

if(WIN32)
    add_executable(ExamSeating WIN32 ${SOURCES} ${HEADERS})
else()
    add_executable(ExamSeating ${SOURCES} ${HEADERS})
endif()

target_link_libraries(ExamSeating PRIVATE Qt6::Widgets)
