set(IMGUI_FOLDER "imgui-1.92.7")

add_library(imgui STATIC
    ${IMGUI_FOLDER}/imgui.cpp
    ${IMGUI_FOLDER}/imgui_draw.cpp
    ${IMGUI_FOLDER}/imgui_tables.cpp
    ${IMGUI_FOLDER}/imgui_widgets.cpp
    ${IMGUI_FOLDER}/imgui_demo.cpp
    ${IMGUI_FOLDER}/backends/imgui_impl_glfw.cpp
    ${IMGUI_FOLDER}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    ${IMGUI_FOLDER}
    ${IMGUI_FOLDER}/backends
)

target_link_libraries(imgui PRIVATE glfw)