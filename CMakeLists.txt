cmake_minimum_required(VERSION 3.19)
project(Losmoc LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Losmoc
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    visualisation/userWidgetsSourceFiles/clocklabel.cpp
    visualisation/userWidgetsHeaderFiles/clocklabel.h
    #visualisation/userWidgetsHeaderFiles/eventWidget.h
    #visualisation/userWidgetsSourceFiles/eventWidget.cpp
    visualisation/userWidgetsHeaderFiles/circleBarWidget.h
    visualisation/userWidgetsSourceFiles/circleBarWidget.cpp
    visualisation/userWidgetsHeaderFiles/losmocPushButton.h
    visualisation/userWidgetsSourceFiles/losmocPushButton.cpp
    visualisation/userPanelsHeaderFiles/logPanel.h
    visualisation/userPanelsSourceFiles/logPanel.cpp
    visualisation/userPanelsHeaderFiles/graphicPanel.h
    visualisation/userPanelsSourceFiles/graphicPanel.cpp
    visualisation/userPanelsHeaderFiles/leftToolBar.h
    visualisation/userPanelsSourceFiles/leftToolBar.cpp
    visualisation/userPanelsHeaderFiles/upToolBar.h
    visualisation/userPanelsSourceFiles/upToolBar.cpp
    visualisation/userPanelsHeaderFiles/menuPanel.h
    visualisation/userPanelsSourceFiles/menuPanel.cpp
    visualisation/userPanelsHeaderFiles/settingsPanel.h
    visualisation/userPanelsSourceFiles/settingsPanel.cpp
    visualisation/userPanelsHeaderFiles/itemsPanel.h
    visualisation/userPanelsSourceFiles/itemsPanel.cpp
    visualisation/userWidgetsHeaderFiles/losmocListWidget.h
    visualisation/userWidgetsSourceFiles/losmocListWidget.cpp

    logic/filtersSource/keyboardFilter.cpp
    logic/filtersHeader/keyboardFilter.h
    logic/geometryModule/header/square.h
    logic/geometryModule/source/square.cpp
    logic/geometryModule/header/primitive.h
    logic/geometryModule/header/rectangle.h
    logic/geometryModule/source/rectangle.cpp
    logic/geometryModule/header/circle.h
    logic/geometryModule/source/circle.cpp
    logic/geometryModule/header/line.h
    logic/geometryModule/source/line.cpp
    build/Qt_6_11_1_shared_Release/style.qss
    logic/geometryModule/header/domain.h
    logic/geometryModule/source/domain.cpp
    visualisation/userWidgetsHeaderFiles/gridGraphicsView.h
    visualisation/userWidgetsSourceFiles/gridGraphicsView.cpp
    logic/geometryModule/header/mesh.h
    logic/geometryModule/source/mesh.cpp
    logic/meshModule/meshGenerator.h
    logic/meshModule/meshGenerator.cpp
    logic/geometryModule/source/primitive.cpp
    logic/geometryModule/header/polygon.h
    logic/geometryModule/source/polygon.cpp




)

#set(QWT_ROOT "C:/msys64/mingw64")
#set(QWT_INCLUDE_DIR ${QWT_ROOT}/include/qwt-qt6)
#set(QWT_LIBRARY ${QWT_ROOT}/lib/libqwt-qt6.dll.a)

target_include_directories(${PROJECT_NAME} PRIVATE ${QWT_INCLUDE_DIR})

target_link_libraries(Losmoc
    PRIVATE
        Qt6::Core
        Qt6::Widgets
)

install(TARGETS Losmoc
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Losmoc
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
