cmake_minimum_required(VERSION 3.21)
project(RobotCity LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Change this if Qt is installed somewhere else.
list(APPEND CMAKE_PREFIX_PATH "E:/Qt/6.8.3/msvc2022_64" "C:/Qt/6.8.3/msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Algorithms and calculations (no GUI).
add_library(core STATIC
    Validation.cpp FCFS.cpp SJF.cpp SRTF.cpp Priority.cpp RoundRobin.cpp
    Metrics.cpp ResultsTable.cpp GanttChart.cpp RunController.cpp)

# Screens and widgets.
add_library(gui STATIC
    MissionScreen.cpp AlgorithmPanel.cpp ComparisonScreen.cpp ResultsScreen.cpp
    GanttChartWidget.cpp SimulationClock.cpp CityScene.cpp SimulationScreen.cpp
    MainWindow.cpp)
target_link_libraries(gui PUBLIC core Qt6::Widgets)

add_executable(RobotCity WIN32 main.cpp)
target_link_libraries(RobotCity PRIVATE gui)

add_executable(AlgorithmTests AlgorithmTests.cpp)
target_link_libraries(AlgorithmTests PRIVATE core)

add_executable(GuiTests GuiTests.cpp)
target_link_libraries(GuiTests PRIVATE gui)

if(MSVC)
    foreach(t core gui RobotCity AlgorithmTests GuiTests)
        target_compile_options(${t} PRIVATE /W4)
    endforeach()
endif()

# Copy the Qt DLLs next to the program so it opens with a double click.
add_custom_command(TARGET RobotCity POST_BUILD
    COMMAND Qt6::windeployqt --no-translations --no-opengl-sw --no-system-d3d-compiler
            $<TARGET_FILE:RobotCity>)