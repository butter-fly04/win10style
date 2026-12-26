cmake_minimum_required(VERSION 3.16)
project(win10style VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(USE_QT5 "Build against Qt5 (Plasma 5) instead of Qt6" OFF)
if(USE_QT5)
    find_package(Qt5 5.15 REQUIRED COMPONENTS Widgets Test)
    set(QT_NS Qt5)
    set(QT_PLUGIN_SUBDIR qt5/plugins/styles)
else()
    find_package(Qt6 REQUIRED COMPONENTS Widgets Test)
    set(QT_NS Qt6)
    set(QT_PLUGIN_SUBDIR qt6/plugins/styles)
endif()
include(GNUInstallDirs)

add_library(win10style_core STATIC
    src/win10style.cpp src/win10style_draw.cpp src/win10style_complex.cpp
    src/win10common.h src/win10style.h)
target_link_libraries(win10style_core PUBLIC ${QT_NS}::Widgets)
target_include_directories(win10style_core PUBLIC src)

# the Qt style plugin: QT_STYLE_OVERRIDE=windows10 / -style windows10
add_library(windows10 MODULE src/plugin.cpp)
target_link_libraries(windows10 PRIVATE win10style_core ${QT_NS}::Widgets)
set_target_properties(windows10 PROPERTIES PREFIX "" LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/styles)
install(TARGETS windows10 LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/${QT_PLUGIN_SUBDIR})

# test gallery + renderer
add_executable(gallery tests/gallery.cpp)
target_link_libraries(gallery PRIVATE win10style_core ${QT_NS}::Widgets)

add_executable(behavior tests/behavior.cpp)
target_link_libraries(behavior PRIVATE win10style_core ${QT_NS}::Widgets ${QT_NS}::Test)
enable_testing()
add_test(NAME behavior COMMAND behavior)
set_tests_properties(behavior PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# settings tool (live preview of padding / font options)
add_executable(win10style-settings tools/settings.cpp)
target_link_libraries(win10style-settings PRIVATE win10style_core ${QT_NS}::Widgets)
install(TARGETS win10style-settings RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES kde/win10style-settings.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)

# KDE integration files (style entry in System Settings, colour scheme)
install(FILES kde/Windows10.colors kde/Windows10Dark.colors DESTINATION share/color-schemes)
