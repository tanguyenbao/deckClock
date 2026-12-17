cmake_minimum_required(VERSION 3.16)

project(App VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Network Widgets Bluetooth)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appApp
    main.cpp
    core/core_proto.h core/core_proto.cpp
    adapters/board_link.h adapters/board_link.cpp
    adapters/system_stats.h adapters/system_stats.cpp
    adapters/media_session.h adapters/media_session.cpp
    adapters/audio_volume.h adapters/audio_volume.cpp
    adapters/gpu_stats.h adapters/gpu_stats.cpp
    adapters/cpu_temperature.h adapters/cpu_temperature.cpp
    adapters/ble_terminal.h adapters/ble_terminal.cpp
    features/alarm_list.h features/alarm_list.cpp
    features/shortcut_list.h features/shortcut_list.cpp
    features/firmware_upload.h features/firmware_upload.cpp
    features/music_feed.h features/music_feed.cpp
    features/backend.h features/backend.cpp
)
target_include_directories(appApp PRIVATE core adapters features)
target_compile_definitions(appApp PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_features(appApp PRIVATE cxx_std_20) # C++/WinRT
target_link_libraries(appApp PRIVATE WindowsApp ole32 ws2_32 shell32 user32 gdi32)

set_source_files_properties(ui/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

set(ui_files
    ui/Main.qml ui/Theme.qml ui/DemoBackend.qml
    ui/LinkPage.qml ui/ShortcutsPage.qml ui/AlarmsPage.qml ui/SettingsPage.qml
    ui/AppText.qml ui/AppButton.qml ui/AppSwitch.qml ui/AppField.qml ui/AppCombo.qml
    ui/Card.qml ui/ProgressLine.qml ui/SettingRow.qml
)
# Put the QML files at the module root, not under ui/.
foreach(ui_file IN LISTS ui_files)
    get_filename_component(file_name ${ui_file} NAME)
    set_source_files_properties(${ui_file} PROPERTIES QT_RESOURCE_ALIAS ${file_name})
endforeach()

qt_add_qml_module(appApp
    URI App
    QML_FILES ${ui_files}
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appApp PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appApp
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appApp
    PRIVATE Qt6::Quick Qt6::QuickControls2 Qt6::Network Qt6::Widgets Qt6::Bluetooth
)

install(TARGETS appApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
