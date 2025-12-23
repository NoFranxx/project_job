cmake_minimum_required(VERSION 3.16)

project(project_job VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appproject_job
    main.cpp
    patient.cpp
    patient.h
    complaint.cpp
    complaint.h
    patientlistmodel.cpp
    patientlistmodel.h
    apiclient.cpp
    apiclient.h
    storagemanager.cpp
    storagemanager.h
)

qt_add_qml_module(appproject_job
    URI project_job
    QML_FILES
        Main.qml
        PatientForm.qml
        ComplaintForm.qml
        PatientDetails.qml
        MedStyle.qml
        MedButton.qml
        MedInput.qml
        PatientCard.qml
        HealthIndicator.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appproject_job PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appproject_job
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appproject_job
    PRIVATE Qt6::Quick
    PRIVATE Qt6::Network
)

include(GNUInstallDirs)
install(TARGETS appproject_job
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
