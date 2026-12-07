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
add_executable(ambiance-quick-probe ambiance-quick-probe.cpp
    ambiance-quick-surface.cpp ambiance-quick-surface.h ../kstyle/ambiancesurfaces.cpp)
set_target_properties(ambiance-quick-probe PROPERTIES AUTOMOC ON)
target_link_libraries(ambiance-quick-probe PRIVATE Qt6::Widgets Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::DBus KF6::ConfigCore KF6::ColorScheme)

# Stage only the three refined controls. Do not install system files.
set(ambiance_style_dir "${CMAKE_CURRENT_BINARY_DIR}/qml/AmbianceQtQuick")
file(MAKE_DIRECTORY "${ambiance_style_dir}")
configure_file(AmbianceQtQuick.qmldir "${ambiance_style_dir}/qmldir" COPYONLY)
foreach(control RangeSlider Switch TextField)
    configure_file("Ambiance${control}.qml" "${ambiance_style_dir}/${control}.qml" COPYONLY)
endforeach()
