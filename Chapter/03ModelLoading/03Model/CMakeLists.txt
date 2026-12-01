
add_executable(model_loading model.h model.cpp model_loading.cpp)

target_include_directories(model_loading PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/"
)

target_link_libraries(model_loading
        PRIVATE
                assimp::assimp OpenGL::GL glm::glm my_shader glad_core mesh stb_image camera my_glwindow

)



# 使用生成器表达式 $<TARGET_FILE_DIR:MyApp> 精确定位可执行文件所在目 
add_custom_command(TARGET model_loading POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/1.model_loading.fs.glsl"
        "${CMAKE_CURRENT_SOURCE_DIR}/1.model_loading.vs.glsl" 
        "$<TARGET_FILE_DIR:model_loading>"
    COMMENT "Copying shaders to $<TARGET_FILE_DIR:model_loading>"
)

add_custom_command(TARGET model_loading POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/backpack/"
        "$<TARGET_FILE_DIR:model_loading>/backpack/"
    COMMENT "Copying backpack to $<TARGET_FILE_DIR:model_loading>"
)
