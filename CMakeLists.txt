cmake_minimum_required(VERSION 3.16)

project(GameVaultStore
    VERSION 1.1.0
    DESCRIPTION "Steam-inspired Qt/C++ desktop digital game storefront with MySQL backend"
    LANGUAGES CXX
)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

set(CORE_SOURCES
    src/models/Game.h
    src/models/User.h
    src/models/Review.h
    src/database/DatabaseManager.h
    src/database/DatabaseManager.cpp
    src/services/AuthService.h
    src/services/AuthService.cpp
    src/services/StoreService.h
    src/services/StoreService.cpp
    src/services/BillingService.h
    src/services/BillingService.cpp
    src/services/AdminService.h
    src/services/AdminService.cpp
)

set(UI_SOURCES
    src/ui/GameCardWidget.h
    src/ui/GameCardWidget.cpp
    src/ui/GameEditorDialog.h
    src/ui/GameEditorDialog.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/MainWindow.ui
)

add_library(gamevault_core STATIC ${CORE_SOURCES})
target_include_directories(gamevault_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(gamevault_core PUBLIC Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Sql)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(GameVaultStore
        MANUAL_FINALIZATION
        src/main.cpp
        ${UI_SOURCES}
        resources.qrc
    )
else()
    add_executable(GameVaultStore
        src/main.cpp
        ${UI_SOURCES}
        resources.qrc
    )
endif()

target_include_directories(GameVaultStore PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(GameVaultStore
    PRIVATE
        gamevault_core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Sql
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.saifullahnaeem.GameVaultStore)
endif()

set_target_properties(GameVaultStore PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS GameVaultStore
    BUNDLE  DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(GameVaultStore)
endif()

option(BUILD_TESTING "Build unit tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_executable(test_billing tests/test_billing.cpp)
    target_include_directories(test_billing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(test_billing PRIVATE gamevault_core)
    add_test(NAME BillingValidationTests COMMAND test_billing)
endif()
