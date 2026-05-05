cmake_minimum_required(VERSION 3.16)
project(Smart_Waste_App VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts PrintSupport Sql Network SerialPort)

# OpenCV
# Keep the OpenCV package path overrideable so the build can be pointed at a
# Qt-compatible binary package without touching the source tree.
set(OpenCV_DIR "C:/msys64/mingw64/lib/cmake/opencv4" CACHE PATH "Path to OpenCVConfig.cmake" FORCE)
find_package(OpenCV REQUIRED)
find_file(OPENCV_FACE_HEADER NAMES opencv2/face.hpp HINTS ${OpenCV_INCLUDE_DIRS} NO_DEFAULT_PATH)
if(OPENCV_FACE_HEADER)
    message(STATUS "OpenCV face module found")
else()
    message(WARNING "opencv2/face.hpp not found")
endif()

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    employepages.cpp employepages.h employepages.ui
    zonepages.cpp zonepages.h
    gestionpoubellepages.cpp gestionpoubellepages.h gestionpoubellepages.ui
    poubelle.cpp poubelle.h
    arduinoserialreader.cpp arduinoserialreader.h
    Loginwindow.cpp Loginwindow.h loginwindow.ui
    facelogindialog.cpp facelogindialog.h
    vehicule.cpp vehicule.h
    connection.h connection.cpp
    smtp.h smtp.cpp
    emaildialog.h emaildialog.cpp
    geminiapi.h geminiapi.cpp
    # PARKING MODULE
    parkingpages.h parkingpages.cpp
    resources.qrc
)

qt_add_executable(Smart_Waste_App MANUAL_FINALIZATION ${PROJECT_SOURCES})

# Bundle the OpenCV runtime DLLs next to the executable so the loader does not
# fall back to an incompatible MSYS2 DLL from the system PATH.
get_filename_component(OPENCV_PREFIX "${OpenCV_DIR}/../../.." ABSOLUTE)
set(OPENCV_RUNTIME_DIR "${OPENCV_PREFIX}/bin")
if(EXISTS "${OPENCV_RUNTIME_DIR}")
    file(GLOB OPENCV_RUNTIME_DLLS "${OPENCV_RUNTIME_DIR}/libopencv_*.dll")
    list(APPEND OPENCV_RUNTIME_DLLS "${OPENCV_RUNTIME_DIR}/libwinpthread-1.dll")
    list(REMOVE_DUPLICATES OPENCV_RUNTIME_DLLS)
    foreach(OPENCV_RUNTIME_DLL IN LISTS OPENCV_RUNTIME_DLLS)
        if(EXISTS "${OPENCV_RUNTIME_DLL}")
            add_custom_command(TARGET Smart_Waste_App POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${OPENCV_RUNTIME_DLL}"
                        $<TARGET_FILE_DIR:Smart_Waste_App>
            )
        endif()
    endforeach()
    install(FILES ${OPENCV_RUNTIME_DLLS}
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
else()
    message(WARNING "OpenCV runtime directory not found: ${OPENCV_RUNTIME_DIR}")
endif()

target_link_libraries(Smart_Waste_App PRIVATE
    Qt6::Widgets
    Qt6::Charts
    Qt6::PrintSupport
    Qt6::Sql
    Qt6::Network
    Qt6::SerialPort
    ${OpenCV_LIBS}
)

set_target_properties(Smart_Waste_App PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Smart_Waste_App
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Smart_Waste_App
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(Smart_Waste_App)
