cmake_minimum_required(VERSION 3.29.3)#与qtcreator14.0中使用的版本保持一致
project(probase_cmake_test CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Gui Network PrintSupport Sql)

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
    Core/db/dbctl.cpp Core/db/dbctl.h)
include_directories(${PROJECT_SOURCE_DIR})

add_subdirectory(ThirdPart/pq_spdlog)
add_subdirectory(ThirdPart/codec)

if(MINGW)
    target_compile_options(probase_cmake_test PRIVATE "-Wa,-mbig-obj")
endif()

target_link_libraries(probase_cmake_test PRIVATE pq_codec pq_spdlog Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::Sql )
