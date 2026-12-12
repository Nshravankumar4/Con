cmake_minimum_required(VERSION 3.16)
project(Automotive_SFC_HMI_Simulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Quick)

find_path(DLT_INCLUDE_DIR dlt/dlt.h)
find_library(DLT_LIBRARY NAMES dlt)

qt_add_executable(Automotive_SFC_HMI_Simulator
    src/main.cpp
    src/DltLogger.cpp
    src/DltLogger.h
    src/SfcClient.cpp
    src/SfcClient.h
    src/HmiController.cpp
    src/HmiController.h
)

qt_add_qml_module(Automotive_SFC_HMI_Simulator
    URI SfcHmiSimulator
    VERSION 1.0
    QML_FILES
        Main.qml
)

target_link_libraries(Automotive_SFC_HMI_Simulator PRIVATE Qt6::Quick)

if(DLT_INCLUDE_DIR AND DLT_LIBRARY)
    message(STATUS "COVESA DLT found: enabling native DLT logging")
    target_include_directories(Automotive_SFC_HMI_Simulator PRIVATE ${DLT_INCLUDE_DIR})
    target_link_libraries(Automotive_SFC_HMI_Simulator PRIVATE ${DLT_LIBRARY})
    target_compile_definitions(Automotive_SFC_HMI_Simulator PRIVATE HAVE_DLT=1)
else()
    message(WARNING "libdlt not found: using console logging fallback. Install libdlt-dev and reconfigure.")
endif()
