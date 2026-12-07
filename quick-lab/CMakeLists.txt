cmake_minimum_required(VERSION 3.16)
project(HumanQtQuickLab LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(Qt6 REQUIRED COMPONENTS Widgets Qml Quick QuickControls2)
add_executable(humanqt-quick-lab main.cpp)
target_link_libraries(humanqt-quick-lab PRIVATE
    Qt6::Widgets Qt6::Qml Qt6::Quick)

add_executable(humanqt-gui-probe gui-probe.cpp)
target_link_libraries(humanqt-gui-probe PRIVATE
    Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2)

add_executable(humanqt-gui-only-probe gui-only-probe.cpp)
target_link_libraries(humanqt-gui-only-probe PRIVATE
    Qt6::Gui Qt6::Qml Qt6::Quick)

# Test the upstream KDE desktop style bridge in both application types.
add_executable(ambiance-quick-probe ambiance-quick-probe.cpp)
target_link_libraries(ambiance-quick-probe PRIVATE Qt6::Widgets Qt6::Qml Qt6::Quick Qt6::QuickControls2)
