add_library(showcase_integration STATIC backend/backend.cpp)
target_include_directories(showcase_integration PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(showcase_integration PUBLIC MyGui::Engine showcase_backend)

if(NOT MYGUI_EXAMPLE_BUILD_APP)
    return()
endif()

my_gui_add_application(my_gui_showcase
    APPLICATION_ID "${showcase_application_id}"
    CHECK_DECLARATIONS
    SOURCES showcase.cpp
    STYLING "${CMAKE_CURRENT_SOURCE_DIR}/styling"
    LIBRARIES showcase_integration
)

if(WIN32)
    configure_file(showcase.rc.in showcase.rc @ONLY)
    target_sources(my_gui_showcase PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/showcase.rc")
endif()

option(MYGUI_EXAMPLE_USE_LLD "Use ld.lld for the MinGW showcase when available" ON)
my_gui_enable_fast_build(my_gui_showcase BINDINGS showcase_integration USE_LLD ${MYGUI_EXAMPLE_USE_LLD})
