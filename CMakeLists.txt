cmake_minimum_required(VERSION 3.16)
project(Moment VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets WebEngineWidgets)

add_executable(moment
    resources.qrc
    src/main.cpp
    src/acrylicwidget.cpp
    src/acrylicwidget.h
    src/tabbar.cpp
    src/tabbar.h
    src/tabwidget.h
    src/browserwindow.cpp
    src/browserwindow.h
    src/webview.cpp
    src/webview.h
    src/thememanager.cpp
    src/thememanager.h
    src/downloadmanager.cpp
    src/downloadmanager.h
    src/historymanager.cpp
    src/historymanager.h
    src/bookmarkmanager.cpp
    src/bookmarkmanager.h
)

target_link_libraries(moment PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::WebEngineWidgets
)

install(TARGETS moment RUNTIME DESTINATION bin)
install(FILES debian/moment.desktop DESTINATION share/applications)

