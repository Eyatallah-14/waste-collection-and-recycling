cmake_minimum_required(VERSION 3.16)

project(Smart_Waste_App VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts PrintSupport Sql Network)

# ── OpenCV (required for face recognition) ──────────────────────────────────
# If CMake can't find OpenCV automatically, set OpenCV_DIR before configuring:
#   cmake -DOpenCV_DIR="C:/opencv/build" ...
# OR in Qt Creator: Projects → Build → CMake → add -DOpenCV_DIR=<path>
#
# You need OpenCV built WITH opencv_contrib (for the face module).
# Recommended install via vcpkg:
#   vcpkg install opencv[contrib] --triplet x64-mingw-dynamic
# Then set: -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
find_package(OpenCV REQUIRED)

# Detect whether the face module (opencv_contrib) is available
find_file(OPENCV_FACE_HEADER
    NAMES opencv2/face.hpp
    HINTS ${OpenCV_INCLUDE_DIRS}
    NO_DEFAULT_PATH
)
if(OPENCV_FACE_HEADER)
    message(STATUS "OpenCV face module found: ${OPENCV_FACE_HEADER}")
else()
    message(WARNING
        "opencv2/face.hpp not found — face recognition will not compile.\n"
        "Install opencv_contrib and rebuild OpenCV, or use vcpkg:\n"
        "  vcpkg install opencv[contrib] --triplet x64-mingw-dynamic")
endif()

set(PROJECT_SOURCES
    main.cpp

    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    employepages.cpp
    employepages.h
    employepages.ui

    zonepages.cpp
    zonepages.h

    gestionpoubellepages.cpp
    gestionpoubellepages.h
    gestionpoubellepages.ui

    # Poubelle model
    poubelle.cpp
    poubelle.h

    Loginwindow.cpp
    Loginwindow.h
    loginwindow.ui

    # Face recognition dialog
    facelogindialog.cpp
    facelogindialog.h

    # Vehicule model
    vehicule.cpp
    vehicule.h

    # DB connection singleton
    connection.h
    connection.cpp

    # SMTP Email
    smtp.h
    smtp.cpp
    emaildialog.h
    emaildialog.cpp

    # Gemini AI Chatbot
    geminiapi.h
    geminiapi.cpp

    resources.qrc
)

qt_add_executable(Smart_Waste_App
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}

)

target_link_libraries(Smart_Waste_App PRIVATE
    Qt6::Widgets
    Qt6::Charts
    Qt6::PrintSupport
    Qt6::Sql
    Qt6::Network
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
