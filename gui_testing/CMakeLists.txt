find_package(Qt6 6.9 REQUIRED COMPONENTS Test)
set(CMAKE_AUTOMOC ON)

qt_add_executable(mygui_example_backend_tests cpp/tst_Backend.cpp)
target_link_libraries(mygui_example_backend_tests PRIVATE showcase_backend Qt6::Test)
add_test(NAME mygui.example.backend COMMAND mygui_example_backend_tests)

qt_add_executable(mygui_example_integration_tests cpp/tst_Integration.cpp)
target_link_libraries(mygui_example_integration_tests PRIVATE showcase_integration Qt6::Test)
if(Qt6_VERSION VERSION_LESS 6.12 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # Qt Test's optional network printers use the superseded C++26 saturate_cast.
    target_compile_options(mygui_example_integration_tests PRIVATE -UQT_NETWORK_LIB)
endif()
add_test(NAME mygui.example.integration COMMAND mygui_example_integration_tests -o -,txt)
set_tests_properties(mygui.example.integration PROPERTIES ENVIRONMENT "QT_FORCE_STDERR_LOGGING=1")

my_gui_add_application(mygui_example_startup SOURCES ../gui_src/showcase.cpp cpp/check_project.cpp
    APPLICATION_ID "${showcase_application_id}"
    STYLING "${PROJECT_SOURCE_DIR}/gui_src/styling" LIBRARIES showcase_integration
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/showcase")
add_test(NAME mygui.example.startup COMMAND mygui_example_startup
    --no-persist --data-root "${CMAKE_CURRENT_BINARY_DIR}/showcase-data" --quit-after 1000)
add_test(NAME mygui.example.declarations COMMAND mygui_example_startup --check-ui)
set_tests_properties(mygui.example.declarations PROPERTIES
    FAIL_REGULAR_EXPRESSION "warning: MyGui:;MyGui warning:" LABELS quick)

qt_add_executable(mygui_example_settings_tests cpp/tst_Settings.cpp)
target_link_libraries(mygui_example_settings_tests PRIVATE Qt6::Test)
target_compile_definitions(mygui_example_settings_tests PRIVATE
    MYGUI_SHOWCASE_EXECUTABLE="$<TARGET_FILE:mygui_example_startup>")
add_dependencies(mygui_example_settings_tests mygui_example_startup)
add_test(NAME mygui.example.settings COMMAND mygui_example_settings_tests)

set_tests_properties(mygui.example.startup mygui.example.settings PROPERTIES
    FAIL_REGULAR_EXPRESSION "Binding loop;TypeError;ReferenceError;Cannot assign;negative cache;unavailable"
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_CONTROLS_STYLE=Basic;QT_QUICK_BACKEND=software;QT_FORCE_STDERR_LOGGING=1"
    TIMEOUT 30)
