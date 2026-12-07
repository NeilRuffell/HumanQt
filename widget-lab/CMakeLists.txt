cmake_minimum_required(VERSION 3.16)
project(HumanQtWidgetLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(KF6Config REQUIRED)
find_package(KF6ColorScheme REQUIRED)

add_executable(humanqt-widget-lab main.cpp)
target_link_libraries(humanqt-widget-lab PRIVATE Qt6::Widgets KF6::ColorScheme KF6::ConfigCore)

# Render deterministic QStyle cases from an explicitly selected plugin binary.
add_executable(humanqt-render-probe render-probe.cpp)
target_link_libraries(humanqt-render-probe PRIVATE Qt6::Widgets)

# The same source-derived surface implementation used by the style target.
add_executable(ambiance-surface-lab ambiance-surface-lab.cpp ../kstyle/ambiancesurfaces.cpp)
target_link_libraries(ambiance-surface-lab PRIVATE Qt6::Widgets)

# Verify normal Qt discovery and startup without direct QPluginLoader injection.
add_executable(ambiance-factory-probe ambiance-factory-probe.cpp)
target_link_libraries(ambiance-factory-probe PRIVATE Qt6::Widgets KF6::ColorScheme KF6::ConfigCore)
