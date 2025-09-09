cmake_minimum_required(VERSION 3.29.3)#与qtcreator14.0中使用的版本保持一致
project(probase_cmake_test CXX)


list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(D_debug)
# set(CMAKE_VERBOSE_MAKEFILE ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(DLL_DIRECTORY "")
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Gui Network PrintSupport Sql)
set(LibSSH2_ROOT "${CMAKE_SOURCE_DIR}/ThirdPart/libssh2/")
find_package(LibSSH2 REQUIRED)


add_executable(${CMAKE_PROJECT_NAME} main.cpp
    Business/sort_simple/controlmanage.cpp Business/sort_simple/controlmanage.h Business/sort_simple/dbasist.cpp
    Business/sort_simple/dbasist.h Business/sort_simple/dbobject.h Business/sort_simple/devsp.cpp Business/sort_simple/devsp.h
    Business/sort_simple/protocol.h Business/sort_simple/udprec.cpp Business/sort_simple/udprec.h
    Core/log/logctl.cpp Core/log/logctl.h
    Core/utility/appinfo.cpp Core/utility/appinfo.h  Core/utility/utility.cpp Core/utility/utility.h
    UI/widget/formchraw.cpp UI/widget/formchraw.h UI/widget/formchraw.ui UI/widget/qcustomplot.cpp UI/widget/qcustomplot.h
    UI/widget/hexedit/chunks.cpp UI/widget/hexedit/chunks.h UI/widget/hexedit/commands.cpp UI/widget/hexedit/commands.h
    UI/widget/hexedit/qhexedit.cpp UI/widget/hexedit/qhexedit.h
    UI/combination/dialog/hexeditdialog.cpp UI/combination/dialog/hexeditdialog.h UI/combination/dialog/hexeditdialog.ui
    mainwindow.cpp mainwindow.h mainwindow.ui
    Core/db/dbctl.cpp Core/db/dbctl.h
    Core/utility/sshcmd.cpp Core/utility/sshcmd.h

    Core/utility/libssh2_setup.h)
include_directories(${PROJECT_SOURCE_DIR})

add_subdirectory(ThirdPart/pq_spdlog)
add_subdirectory(ThirdPart/codec)

if(MINGW)
    target_compile_options(probase_cmake_test PRIVATE "-Wa,-mbig-obj")
    log_debug("CMAKE_LIBRARY_PATH:${CMAKE_LIBRARY_PATH}" ${CMAKE_CURRENT_LIST_LINE})
    get_filename_component(TP_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)
    log_debug("CMAKE_CXX_COMPILER is:${CMAKE_CXX_COMPILER}" ${CMAKE_CURRENT_LIST_LINE})
    LIST(APPEND DLL_DIRECTORY ${TP_DIR})
endif()

add_library(testlib)
target_link_libraries(testlib INTERFACE LibSSH2::LibSSH2)

target_link_libraries(probase_cmake_test PRIVATE pq_codec pq_spdlog
    Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::Sql
    testlib)

get_target_property(libinfo probase_cmake_test "INCLUDE_DIRECTORIES")#COMPILE_OPTIONS
log_debug("libinfo>>${libinfo}" ${CMAKE_CURRENT_LIST_LINE})

get_directory_property(link_dir probase_cmake_test "LINK_DIRECTORIES")
log_debug("link_dir>>${link_dir}" ${CMAKE_CURRENT_LIST_LINE})

get_target_property(link_lib probase_cmake_test "LINK_LIBRARIES")
log_debug("link_lib>>${link_lib}" ${CMAKE_CURRENT_LIST_LINE})

get_target_property(qtGui_lib_path Qt5::Gui "IMPORTED_LOCATION_RELEASE")
log_debug("qtGui_lib_path>>${qtGui_lib_path}" ${CMAKE_CURRENT_LIST_LINE})

if(TARGET Qt5::Gui)
    get_target_property(t Qt5::Gui "IMPORTED_LOCATION_DEBUG")
    log_debug("Qt5::Gui>>${t}" ${CMAKE_CURRENT_LIST_LINE})

else()
        log_debug("Qt5 is not a target" ${CMAKE_CURRENT_LIST_LINE})
endif()

get_target_property(Libssh2_dll_path LibSSH2::LibSSH2 "IMPORTED_LOCATION")
log_debug("Libssh2_dll_path>>${Libssh2_dll_path}" ${CMAKE_CURRENT_LIST_LINE})

get_filename_component(TP_DIRECTORY ${Libssh2_dll_path} DIRECTORY)
log_debug("TP_DIRECTORY>>${TP_DIRECTORY}" ${CMAKE_CURRENT_LIST_LINE})

LIST(APPEND DLL_DIRECTORY ${TP_DIRECTORY})


log_debug("DLL_DIRECTORY>>${DLL_DIRECTORY}" ${CMAKE_CURRENT_LIST_LINE})


get_property(all_targets DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY BUILDSYSTEM_TARGETS)
log_debug("all_targets>>${all_targets}"${CMAKE_CURRENT_LIST_LINE})


file(GENERATE OUTPUT "${CMAKE_SOURCE_DIR}/set_and_excute.bat"
    CONTENT 
    "
    echo off
    set PATH=${DLL_DIRECTORY};%PATH%
    echo %PATH%
    cd ${CMAKE_BINARY_DIR} && ${CMAKE_PROJECT_NAME}.exe
    "
)
