cmake_minimum_required(VERSION 3.21)

project(memory_viewer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core Gui)

set(MEMORY_VIEWER_SOURCES
    src/main.cpp
    src/app/MainController.cpp
    src/platform/SystemFactory.cpp
    src/ui/MainWindow.cpp
    src/ui/models/ProcessTableModel.cpp
    src/ui/widgets/MemoryDonutWidget.cpp
)

set(MEMORY_VIEWER_HEADERS
    src/app/MainController.h
    src/core/models/SystemSnapshot.h
    src/platform/IMemoryOptimizer.h
    src/platform/ISystemMonitor.h
    src/platform/SystemFactory.h
    src/platform/linux/LinuxMemoryOptimizer.h
    src/platform/linux/LinuxSystemMonitor.h
    src/platform/windows/WindowsMemoryOptimizer.h
    src/platform/windows/WindowsSystemMonitor.h
    src/ui/MainWindow.h
    src/ui/models/ProcessTableModel.h
    src/ui/widgets/MemoryDonutWidget.h
)

if(WIN32)
    list(APPEND MEMORY_VIEWER_SOURCES
        src/platform/windows/WindowsMemoryOptimizer.cpp
        src/platform/windows/WindowsSystemMonitor.cpp
    )
else()
    list(APPEND MEMORY_VIEWER_SOURCES
        src/platform/linux/LinuxMemoryOptimizer.cpp
        src/platform/linux/LinuxSystemMonitor.cpp
    )
endif()

add_executable(memory_viewer
    ${MEMORY_VIEWER_SOURCES}
    ${MEMORY_VIEWER_HEADERS}
)

target_include_directories(memory_viewer PRIVATE src)

target_link_libraries(memory_viewer PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

if(WIN32)
    target_link_libraries(memory_viewer PRIVATE psapi)
endif()
