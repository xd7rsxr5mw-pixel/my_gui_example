add_library(showcase_bindings STATIC bindings/bindings.cpp bindings/bindings.hpp)
my_gui_register_bindings(showcase_bindings HEADER bindings/bindings.hpp CLASS showcase::Bindings)
target_include_directories(showcase_bindings PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(showcase_bindings PUBLIC MyGui::Engine PRIVATE showcase_backend)

if(NOT MYGUI_EXAMPLE_BUILD_APP)
    return()
endif()

my_gui_add_application(my_gui_showcase
    APPLICATION_ID "${showcase_application_id}"
    CHECK_DECLARATIONS
    SOURCES showcase.cpp
    LAYOUT_ALIASES ${showcase_layout_aliases}
    STYLING "${CMAKE_CURRENT_SOURCE_DIR}/styling"
    LIBRARIES showcase_bindings
)

if(WIN32)
    configure_file(showcase.rc.in showcase.rc @ONLY)
    target_sources(my_gui_showcase PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/showcase.rc")
endif()

option(MYGUI_EXAMPLE_USE_LLD "Use ld.lld for the MinGW showcase when available" ON)
my_gui_enable_fast_build(my_gui_showcase BINDINGS showcase_bindings USE_LLD ${MYGUI_EXAMPLE_USE_LLD})
