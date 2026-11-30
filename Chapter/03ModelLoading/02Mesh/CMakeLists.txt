


add_library(mesh STATIC mesh.h mesh.cpp)

target_include_directories(mesh PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/"
)

target_link_libraries(mesh
        PRIVATE
                assimp::assimp OpenGL::GL glm::glm my_shader glad_core

)