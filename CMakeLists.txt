cmake_minimum_required(VERSION 3.19)
project(Semana5 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(Semana5
    main.cpp
    order.h
)

target_link_libraries(Semana5
    PRIVATE
        Qt::Core
)

include(GNUInstallDirs)

install(TARGETS Semana5
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
