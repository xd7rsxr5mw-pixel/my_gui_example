find_package(Qt6 6.9 REQUIRED COMPONENTS Test)
set(CMAKE_AUTOMOC ON)

qt_add_executable(mygui_example_backend_tests cpp/tst_Backend.cpp)
target_link_libraries(mygui_example_backend_tests PRIVATE showcase_backend Qt6::Test)
add_test(NAME mygui.example.backend COMMAND mygui_example_backend_tests)

qt_add_executable(mygui_example_binding_tests cpp/tst_Bindings.cpp)
target_link_libraries(mygui_example_binding_tests PRIVATE showcase_bindings Qt6::Test)
add_test(NAME mygui.example.bindings COMMAND mygui_example_binding_tests -o -,txt)
set_tests_properties(mygui.example.bindings PROPERTIES ENVIRONMENT "QT_FORCE_STDERR_LOGGING=1")

my_gui_add_application(mygui_example_startup SOURCES ../gui_src/showcase.cpp
    LAYOUT_ALIASES ${showcase_layout_aliases}
    STYLING "${PROJECT_SOURCE_DIR}/gui_src/styling" LIBRARIES showcase_bindings
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/showcase")
add_test(NAME mygui.example.startup COMMAND mygui_example_startup
    --no-persist --data-root "${CMAKE_CURRENT_BINARY_DIR}/showcase-data" --quit-after 1000)
add_test(NAME mygui.example.declarations COMMAND mygui_example_startup --check-ui)
set_tests_properties(mygui.example.declarations PROPERTIES FAIL_REGULAR_EXPRESSION "warning: MyGui:" LABELS quick)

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
