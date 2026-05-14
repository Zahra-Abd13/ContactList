cmake_minimum_required(VERSION 3.16)

project(QtVsCodeExample VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON) 
set(CMAKE_AUTORCC ON) 
set(CMAKE_AUTOUIC ON) 

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(QtVsCodeExample
    main.cpp
    ContactManager.cpp
    ContactManager.h
    Contact.h
    Contact.cpp
    
    FileManager.h
    FileManager.cpp
    functions.cpp
    functions.h
    globals.h
    globals.cpp
    
)

target_link_libraries(QtVsCodeExample PRIVATE Qt6::Widgets)