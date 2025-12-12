cmake_minimum_required(VERSION 3.16)
project(Balista VERSION "1.0.0" LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR})

# Используем Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets PrintSupport)

if(WIN32)
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_executable(${PROJECT_NAME}
        "main.cpp"
        "src/widget.cpp"
        "src/qcustomplot.cpp"
        "src/app.rc"
        "src/res.qrc"
    )
  else()
    add_executable(${PROJECT_NAME} WIN32
        "main.cpp"
        "src/widget.cpp"
        "src/qcustomplot.cpp"
        "src/res.qrc"
        "src/app.rc"
    )
    endif()
endif()



target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport)

install(TARGETS ${PROJECT_NAME} DESTINATION .)

include(InstallRequiredSystemLibraries)

install(
    PROGRAMS ${CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS}
    DESTINATION "."
)

if(WIN32)
    if(Qt5_FOUND AND WIN32 AND TARGET Qt5::qmake AND NOT TARGET Qt5::windeployqt)
        get_target_property(_qt5_qmake_location Qt5::qmake IMPORTED_LOCATION)
    
        execute_process(
            COMMAND "${_qt5_qmake_location}" -query QT_INSTALL_PREFIX
            RESULT_VARIABLE return_code
            OUTPUT_VARIABLE qt5_install_prefix
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )

        set(imported_location "${qt5_install_prefix}/bin/windeployqt.exe")
    
        if(EXISTS ${imported_location})
            add_executable(Qt5::windeployqt IMPORTED)

            set_target_properties(Qt5::windeployqt PROPERTIES
                IMPORTED_LOCATION ${imported_location}
            )
        endif()
    endif()

    if(TARGET Qt5::windeployqt)
        # execute windeployqt in a tmp directory when installing
        install(CODE "
            execute_process(
                COMMAND \"${CMAKE_COMMAND}\" -E remove_directory \"${CMAKE_CURRENT_BINARY_DIR}/windeployqt\"
            )
            execute_process(
                COMMAND \"${qt5_install_prefix}/bin/windeployqt.exe\"
                    --no-translations --compiler-runtime
                    --dir \"${CMAKE_CURRENT_BINARY_DIR}/windeployqt\"
                    \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Balista.exe\"
            )
            "
        )

        # copy deployment directory during installation
        install(
            DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/windeployqt/"
            DESTINATION "."
        )
    endif()

    set_property(INSTALL "${PROJECT_NAME}.exe" PROPERTY CPACK_DESKTOP_SHORTCUTS "${PROJECT_NAME}")
    set_property(INSTALL "${PROJECT_NAME}.exe" PROPERTY CPACK_START_MENU_SHORTCUTS "${PROJECT_NAME}")
endif()
    
set(CPACK_PACKAGE_VERSION "${${PROJECT_NAME}_VERSION}")
set(CPACK_PACKAGE_VENDOR "JSC V.V. Tikhomirov Scientific Research Institute of Instrument Design")
set(CPACK_PACKAGE_CONTACT "niip@niip.ru")
set(CPACK_PACKAGE_DESCRIPTION "Balista Calc")

if(WIN32)
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
    set(CPACK_WIX_UPGRADE_GUID "{F3A4C6D8-2E5B-4A7C-9D1F-0A8B7C6D9E2F}")
    set(CPACK_WIX_CULTURES "ru-RU")
    set(CPACK_WIX_PRODUCT_ICON "${CMAKE_CURRENT_SOURCE_DIR}/src/logo.ico")
    set(CPACK_WIX_CREATE_DESKTOP_SHORTCUT ON)
    set(CPACK_WIX_CREATE_PROGRAM_MENU_SHORTCUTS ON)
    set(CPACK_WIX_UI_REF "WixUI_InstallDir")
endif()

include(CPack)