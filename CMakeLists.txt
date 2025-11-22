cmake_minimum_required(VERSION 3.19)
project(LabS6 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(LabS6
    main.cpp
    algorithms.h algorithms.cpp
    fsystem.h fsystem.cpp
)

target_link_libraries(LabS6
    PRIVATE
        Qt::Core
)

include(GNUInstallDirs)

install(TARGETS LabS6
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
