# Создаем исполняемый файл desktop_app
add_executable(desktop_app
    main_desktop.cpp
    MainWindow.cpp
    BottomPanel.cpp
    ChatWindow.cpp
    SettingsWindow.cpp
    AddContactDialog.cpp
    ContactListWidget.cpp
    ChatAreaWidget.cpp
    resources.qrc
)


find_package(PkgConfig REQUIRED)

find_package(Boost REQUIRED COMPONENTS filesystem)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Svg)

pkg_check_modules(NICE REQUIRED IMPORTED_TARGET nice)

include_directories(${NICE_INCLUDE_DIRS})
link_directories(${NICE_LIBRARY_DIRS})


qt_add_resources(RESOURCES resources.qrc)
target_sources(desktop_app PRIVATE ${RESOURCES})


target_link_libraries(desktop_app PRIVATE
    core

    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
    Qt6::Svg

    Boost::filesystem

    ${GLIB_LIBRARIES}
    ${NICE_LIBRARIES}
    ${SECP256K1_LIBRARIES}
    ${MINIUPNPC_LIBRARIES}
    ${CURL_LIBRARIES}
    ${OPENSSL_LIBRARIES}
)
