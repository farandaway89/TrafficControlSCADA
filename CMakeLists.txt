
cmake_minimum_required(VERSION 3.16)
project(TrafficControlSCADA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt5 components
find_package(Qt5 COMPONENTS Widgets Network Sql REQUIRED)

# Create executable
add_executable(traffic_scada main.cpp mainwindow_minimal.cpp)

# Link libraries
target_link_libraries(traffic_scada PRIVATE 
    Qt5::Widgets 
    Qt5::Network 
    Qt5::Sql
)

# Set target properties
set_target_properties(traffic_scada PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)
