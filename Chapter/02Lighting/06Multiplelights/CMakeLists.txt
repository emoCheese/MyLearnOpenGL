add_executable(multiple_lights multiple_lights.cpp)

target_compile_features(multiple_lights PRIVATE cxx_std_20)
add_compile_options(/utf-8)

target_link_libraries(multiple_lights PRIVATE
        OpenGL::GL glfw glad_core glm::glm my_shader stb_image my_gl_utility camera my_glwindow
)

# 使用生成器表达式 $<TARGET_FILE_DIR:MyApp> 精确定位可执行文件所在目 
add_custom_command(TARGET multiple_lights POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/6.multiple_lights.fs.glsl"
        "${CMAKE_CURRENT_SOURCE_DIR}/6.multiple_lights.vs.glsl" 
        "${CMAKE_CURRENT_SOURCE_DIR}/6.light_cube.fs.glsl"
        "${CMAKE_CURRENT_SOURCE_DIR}/6.light_cube.vs.glsl"
        "${CMAKE_CURRENT_SOURCE_DIR}/container2.png"
        "${CMAKE_CURRENT_SOURCE_DIR}/container2_specular.png"
        "$<TARGET_FILE_DIR:multiple_lights>"
    COMMENT "Copying shaders to $<TARGET_FILE_DIR:multiple_lights>"
)
