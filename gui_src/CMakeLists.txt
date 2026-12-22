add_library(showcase_bindings STATIC bindings/bindings.cpp bindings/bindings.hpp)
target_include_directories(showcase_bindings PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(showcase_bindings PUBLIC MyGui::Engine PRIVATE showcase_backend)

if(MYGUI_EXAMPLE_BUILD_APP)
    my_gui_add_application(my_gui_showcase
        SOURCES showcase.cpp
        STYLING "${CMAKE_CURRENT_SOURCE_DIR}/styling"
        LIBRARIES showcase_bindings
    )
endif()
