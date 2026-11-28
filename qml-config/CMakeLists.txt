cmake_minimum_required(VERSION 3.16)
project(HumanQtQuickConfig LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Qml DBus)
find_package(KF6Config REQUIRED)
add_library(humanqtquickconfig MODULE settingsplugin.cpp)
target_link_libraries(humanqtquickconfig PRIVATE
    Qt6::Core Qt6::Qml Qt6::DBus KF6::ConfigCore)
set(module_dir "${CMAKE_CURRENT_BINARY_DIR}/imports/HumanQtQuickConfig")
file(MAKE_DIRECTORY "${module_dir}")
set_target_properties(humanqtquickconfig PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${module_dir}")
configure_file(qmldir "${module_dir}/qmldir" COPYONLY)
