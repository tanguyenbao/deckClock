# Wraps the LVGL Pro project in ../../../UI. The editor owns that folder.
set(UI_DIR ${CMAKE_CURRENT_LIST_DIR}/../../../UI)
set(LV_EDITOR_PROJECT_SOURCES)
include(${UI_DIR}/file_list_gen.cmake)
idf_component_register(SRCS ${LV_EDITOR_PROJECT_SOURCES}
                       INCLUDE_DIRS ${UI_DIR}
                       REQUIRES lvgl__lvgl
                       LDFRAGMENTS linker.lf)
target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
target_compile_options(${COMPONENT_LIB} PRIVATE -w)
