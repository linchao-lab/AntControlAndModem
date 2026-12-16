cmake_minimum_required(VERSION 3.21)
project(AntControlAndModemNext VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
if(MSVC)
    add_compile_options(/utf-8)
endif()
find_package(Qt6 6.5 REQUIRED COMPONENTS Quick QuickControls2 Network)
add_library(station STATIC
    libs/transport/Links.cpp libs/protocol/Protocol.cpp
    plugins/antenna/Antenna.cpp plugins/modem/Modem.cpp
    libs/ui/Station.cpp)
target_include_directories(station PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(station PUBLIC Qt6::Network)
add_executable(AntControlAndModemNext WIN32 apps/shell/main.cpp)
target_compile_definitions(AntControlAndModemNext PRIVATE STATION_VERSION="${PROJECT_VERSION}")
if(WIN32)
    target_sources(AntControlAndModemNext PRIVATE apps/shell/app.rc)
endif()
target_link_libraries(AntControlAndModemNext PRIVATE station Qt6::Quick Qt6::QuickControls2)
qt_add_resources(AntControlAndModemNext "defaults" PREFIX "/defaults" FILES AntConfig.ini)
file(GLOB_RECURSE interface CONFIGURE_DEPENDS apps/shell/qml/*)
qt_add_resources(AntControlAndModemNext "ui" PREFIX "/" BASE apps/shell FILES ${interface})
foreach(config IN ITEMS ThisConfig.ini AntConfig.ini)
    configure_file(${config} ${config} COPYONLY)
endforeach()
include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    add_executable(station_tests tests/station.cpp)
    target_link_libraries(station_tests PRIVATE station)
    add_test(NAME station COMMAND station_tests)
    add_executable(ui_tests tests/ui.cpp)
    target_compile_definitions(ui_tests PRIVATE STATION_VERSION="${PROJECT_VERSION}")
    target_link_libraries(ui_tests PRIVATE station Qt6::Quick Qt6::QuickControls2 Qt6::Test)
    qt_add_resources(ui_tests "testUi" PREFIX "/" BASE apps/shell FILES ${interface})
    add_test(NAME ui COMMAND ui_tests)
    set_tests_properties(ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")
    if(WIN32 AND IS_DIRECTORY "$ENV{SystemRoot}/Fonts")
        # The offscreen platform does not pick up the Windows font directory itself.
        set_property(TEST ui APPEND PROPERTY ENVIRONMENT "QT_QPA_FONTDIR=$ENV{SystemRoot}/Fonts")
    endif()
endif()

if(WIN32)
    set(STATION_DEPLOY_DIR "${CMAKE_BINARY_DIR}/deploy")
    file(MAKE_DIRECTORY "${STATION_DEPLOY_DIR}")
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${Qt6_DIR}/../../../bin")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET AntControlAndModemNext POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${STATION_DEPLOY_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:AntControlAndModemNext>"
                "${STATION_DEPLOY_DIR}/AntControlAndModemNext.exe"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_SOURCE_DIR}/ThisConfig.ini" "${STATION_DEPLOY_DIR}/ThisConfig.ini"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_SOURCE_DIR}/AntConfig.ini" "${STATION_DEPLOY_DIR}/AntConfig.ini"
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                $<$<CONFIG:Release>:--release>
                --no-translations --compiler-runtime
                --qmldir "${CMAKE_SOURCE_DIR}/apps/shell/qml"
                "${STATION_DEPLOY_DIR}/AntControlAndModemNext.exe"
            COMMENT "Stage Qt runtime for the installer"
        )
    else()
        message(WARNING "windeployqt not found; the installer cannot be built")
    endif()
    install(DIRECTORY "${STATION_DEPLOY_DIR}/"
        DESTINATION bin
        USE_SOURCE_PERMISSIONS
        PATTERN ".qt" EXCLUDE
        PATTERN ".station-write-probe" EXCLUDE
        PATTERN "*.log" EXCLUDE
    )

    # Inno Setup 6, same wizard as GCSPlatform: modern dynamic, zh, desktop shortcut.
    set(CPACK_GENERATOR "INNOSETUP")
    set(CPACK_PACKAGE_NAME "GainsatStationControl")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-Setup-win64")
    set(CPACK_PACKAGE_VENDOR "北京增益星通科技有限公司")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "Gainsat Station Control")
    set(CPACK_PACKAGE_EXECUTABLES "AntControlAndModemNext" "Gainsat Station Control")
    set(CPACK_CREATE_DESKTOP_LINKS AntControlAndModemNext)
    set(CPACK_INNOSETUP_ARCHITECTURE "x64")
    set(CPACK_INNOSETUP_USE_MODERN_WIZARD ON)
    set(CPACK_INNOSETUP_USE_CMAKE_BOOL_FORMAT ON)
    set(CPACK_INNOSETUP_SETUP_WizardStyle "modern dynamic")
    set(CPACK_INNOSETUP_SETUP_AppName "Gainsat Station Control")
    set(CPACK_INNOSETUP_SETUP_AppPublisher "北京增益星通科技有限公司")
    set(CPACK_INNOSETUP_SETUP_AppPublisherURL "https://www.gainsat.cn/")
    set(CPACK_INNOSETUP_SETUP_ShowLanguageDialog "no")
    set(CPACK_INNOSETUP_ICON_FILE "${CMAKE_SOURCE_DIR}/apps/shell/app.ico")
    set(CPACK_INNOSETUP_PROGRAM_MENU_FOLDER "Gainsat Station Control")
    set(_station_zh_isl "${CMAKE_SOURCE_DIR}/packaging/windows/languages/ChineseSimplified.isl")
    if(NOT EXISTS "${_station_zh_isl}")
        message(WARNING "Missing ${_station_zh_isl}; the installer wizard falls back to English")
        set(CPACK_INNOSETUP_LANGUAGES "english")
    else()
        file(TO_NATIVE_PATH "${_station_zh_isl}" STATION_INNO_ZH_ISL)
        configure_file(
            "${CMAKE_SOURCE_DIR}/packaging/windows/inno-language-zh.iss.in"
            "${CMAKE_BINARY_DIR}/packaging/inno-language-zh.iss"
            @ONLY
        )
        set(CPACK_INNOSETUP_EXTRA_SCRIPTS "${CMAKE_BINARY_DIR}/packaging/inno-language-zh.iss")
    endif()
    unset(_station_zh_isl)
    unset(STATION_INNO_ZH_ISL)
    set(CPACK_INNOSETUP_IGNORE_LICENSE_PAGE ON)
    set(CPACK_INNOSETUP_CREATE_UNINSTALL_LINK ON)
    set(CPACK_INNOSETUP_SETUP_AppId "{{7C2E9A14-5B68-4D31-A0F6-8E3C1D9B4725}}")
    set(CPACK_INNOSETUP_SETUP_AppVerName "Gainsat Station Control ${PROJECT_VERSION}")
    set(CPACK_INNOSETUP_SETUP_UninstallDisplayName "Gainsat Station Control")
    set(CPACK_INNOSETUP_SETUP_UsePreviousAppDir "no")
    set(CPACK_INNOSETUP_SETUP_UsePreviousTasks "no")
    set(CPACK_INNOSETUP_SETUP_CloseApplications "force")
    set(CPACK_INNOSETUP_SETUP_CloseApplicationsFilter "AntControlAndModemNext.exe")
    set(CPACK_INNOSETUP_DEFINE_STATION_PKG_VERSION "${PROJECT_VERSION}")
    set(CPACK_INNOSETUP_CODE_FILES "${CMAKE_SOURCE_DIR}/packaging/windows/inno-upgrade-code.iss")
    if(EXISTS "C:/Program Files (x86)/Inno Setup 6/ISCC.exe")
        set(CPACK_INNOSETUP_EXECUTABLE "C:/Program Files (x86)/Inno Setup 6/ISCC.exe")
    endif()
endif()
include(CPack)

if(WIN32)
    add_custom_target(installer
        COMMAND powershell -ExecutionPolicy Bypass -File
            "${CMAKE_SOURCE_DIR}/packaging/windows/make-package.ps1" -SkipBuild
        DEPENDS AntControlAndModemNext
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Generate Inno Setup installer (CPack + zh/desktop patch)"
        USES_TERMINAL
    )
endif()

