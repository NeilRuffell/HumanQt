cmake_minimum_required(VERSION 3.16)
project(HumanQtQuickLab LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(Qt6 REQUIRED COMPONENTS Widgets Qml Quick QuickControls2 DBus)
find_package(KF6Config REQUIRED)
find_package(KF6ColorScheme REQUIRED)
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
set_target_properties(ambiance-quick-probe PROPERTIES AUTOMOC ON)
target_link_libraries(ambiance-quick-probe PRIVATE Qt6::Widgets Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::DBus KF6::ConfigCore KF6::ColorScheme)

# Use the exact same QML plugin target and sources as the main build.
set(AMBIANCE_QML_BUILD_ROOT "${CMAKE_CURRENT_BINARY_DIR}/qml")
add_subdirectory(../qml-ambiance ambiance-qml)
add_dependencies(ambiance-quick-probe ambiancequick)

# Pure QGuiApplication startup diagnostic, deliberately without Widgets.
add_executable(ambiance-native-gui-probe ambiance-native-gui-probe.cpp)
target_link_libraries(ambiance-native-gui-probe PRIVATE Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2)
