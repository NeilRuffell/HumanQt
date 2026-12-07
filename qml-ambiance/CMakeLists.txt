# SPDX-License-Identifier: GPL-3.0-or-later
# The main build and the isolated Quick lab share this exact target.
find_package(Qt6 REQUIRED COMPONENTS Widgets Qml Quick)
if(NOT DEFINED AMBIANCE_QML_BUILD_ROOT)
    set(AMBIANCE_QML_BUILD_ROOT "${CMAKE_CURRENT_BINARY_DIR}/imports")
endif()
set(style_dir "${AMBIANCE_QML_BUILD_ROOT}/AmbianceQtQuick")
set(surface_dir "${AMBIANCE_QML_BUILD_ROOT}/HumanQt/AmbianceSurfaces")
file(MAKE_DIRECTORY "${style_dir}" "${surface_dir}")
add_library(ambiancequick MODULE ambiance-quick-plugin.cpp
    ambiance-quick-surface.cpp ambiance-quick-surface.h
    ../kstyle/ambiancesurfaces.cpp)
set_target_properties(ambiancequick PROPERTIES
    AUTOMOC ON PREFIX "lib" LIBRARY_OUTPUT_DIRECTORY "${surface_dir}")
target_link_libraries(ambiancequick PRIVATE Qt6::Widgets Qt6::Qml Qt6::Quick)
configure_file(surface.qmldir "${surface_dir}/qmldir" COPYONLY)
configure_file(style.qmldir "${style_dir}/qmldir" COPYONLY)
foreach(control RangeSlider Switch TextField)
    configure_file("${control}.qml" "${style_dir}/${control}.qml" COPYONLY)
endforeach()

# Separate component preserves the existing seven-file style deployment
# and its rollback contract. Do not overwrite KDE-owned modules.
if(DEFINED KDE_INSTALL_QMLDIR)
    install(TARGETS ambiancequick
        LIBRARY DESTINATION "${KDE_INSTALL_QMLDIR}/HumanQt/AmbianceSurfaces"
        COMPONENT AmbianceQuickStyle)
    install(FILES "${surface_dir}/qmldir"
        DESTINATION "${KDE_INSTALL_QMLDIR}/HumanQt/AmbianceSurfaces"
        COMPONENT AmbianceQuickStyle)
    install(FILES "${style_dir}/qmldir" RangeSlider.qml Switch.qml TextField.qml
        DESTINATION "${KDE_INSTALL_QMLDIR}/AmbianceQtQuick"
        COMPONENT AmbianceQuickStyle)
endif()
