cmake_minimum_required(VERSION 3.21)
project(EasternWashingtonPreview VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

add_library(travel-model STATIC src/map.cpp src/preview_model.cpp)
target_include_directories(travel-model PUBLIC src)
set_target_properties(travel-model PROPERTIES AUTOMOC OFF AUTOUIC OFF)

add_library(travel-widgets STATIC src/game_window.cpp src/game_window.h)
target_link_libraries(travel-widgets PUBLIC travel-model Qt6::Widgets)

qt_add_executable(eastern-washington src/main.cpp)
target_link_libraries(eastern-washington PRIVATE travel-widgets)
set_target_properties(eastern-washington PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "Eastern Washington"
    MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.MuhammadAkram00.eastern-washington-preview"
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
)

include(GNUInstallDirs)
install(TARGETS eastern-washington
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
qt_generate_deploy_app_script(
    TARGET eastern-washington OUTPUT_SCRIPT deploy_script NO_TRANSLATIONS
)
install(SCRIPT ${deploy_script})
install(FILES README.md THIRD-PARTY-NOTICES.md DESTINATION ${CMAKE_INSTALL_DATADIR}/eastern-washington)
install(DIRECTORY licenses/ DESTINATION ${CMAKE_INSTALL_DATADIR}/eastern-washington/licenses)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    add_executable(travel-tests tests/travel_tests.cpp)
    set_target_properties(travel-tests PROPERTIES AUTOMOC OFF AUTOUIC OFF)
    target_link_libraries(travel-tests PRIVATE travel-model)
    add_test(NAME all-shortest-routes COMMAND travel-tests)

    add_executable(ui-tests tests/ui_tests.cpp)
    target_link_libraries(ui-tests PRIVATE travel-widgets Qt6::Test)
    add_test(NAME graphical-travel-controls COMMAND ui-tests)
    set_tests_properties(graphical-travel-controls PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 60
    )
endif()
