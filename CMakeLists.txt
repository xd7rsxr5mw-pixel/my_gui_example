cmake_minimum_required(VERSION 3.30)
project(MyGuiExample VERSION 1.2.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# The showcase uses headers. Keep GCC's module mapper flags out of clangd's database.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
option(MYGUI_EXAMPLE_BUILD_APP "Build the example application" ON)
option(MYGUI_EXAMPLE_BUILD_TESTS "Build the example's backend and startup tests" OFF)
option(MYGUI_ENGINE_BUILD_TESTS "Build the reusable engine's tests" OFF)

find_package(Qt6 6.9 REQUIRED COMPONENTS Qml Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.9)

set(MYGUI_ENGINE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/gui_engine" CACHE PATH
    "Local MyGui engine checkout to build in this configuration")
if(NOT EXISTS "${MYGUI_ENGINE_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "The engine submodule is missing. Run: git submodule update --init --recursive")
endif()
if(MYGUI_EXAMPLE_BUILD_TESTS OR MYGUI_ENGINE_BUILD_TESTS)
    enable_testing()
endif()
add_subdirectory("${MYGUI_ENGINE_SOURCE_DIR}" gui_engine)
get_directory_property(engine_version DIRECTORY "${MYGUI_ENGINE_SOURCE_DIR}" DEFINITION PROJECT_VERSION)
if(engine_version VERSION_LESS "3.1.0" OR engine_version VERSION_GREATER_EQUAL "4.0.0")
    message(FATAL_ERROR "This showcase needs my_gui_engine 3.1.0 or later in the 3.x series. Found ${engine_version}. Check gui_engine or MYGUI_ENGINE_SOURCE_DIR.")
endif()

# Preserve existing settings even when the executable or window is renamed.
set(showcase_application_id "my_gui.showcase")
if(MYGUI_EXAMPLE_BUILD_APP OR MYGUI_EXAMPLE_BUILD_TESTS)
    add_subdirectory(backend)
    add_subdirectory(gui_src)
endif()
if(MYGUI_EXAMPLE_BUILD_TESTS)
    add_subdirectory(gui_testing)
endif()

# clangd needs a stable path across presets. Test files require their own Qt
# include paths and generated MOC files, even when the editor uses Release.
if(CMAKE_EXPORT_COMPILE_COMMANDS AND CMAKE_GENERATOR MATCHES "Ninja|Makefiles")
    if(MYGUI_EXAMPLE_BUILD_TESTS)
        set(editor_dir "${PROJECT_SOURCE_DIR}/gui_testing/.artifacts")
    else()
        set(editor_dir "${PROJECT_SOURCE_DIR}/.generated")
    endif()
    add_custom_target(showcase_editor_commands ALL
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${editor_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_BINARY_DIR}/compile_commands.json" "${editor_dir}/compile_commands.json"
        VERBATIM)
    if(TARGET showcase_integration)
        add_dependencies(showcase_integration showcase_editor_commands)
    endif()
endif()
