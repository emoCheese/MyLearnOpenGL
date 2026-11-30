#pragma once

#include <assimp/types.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

#include "shader.h"

struct Vertex {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TexCoords;
};

struct Texture {
        std::string type;
	unsigned int id;
	aiString path;  // 我们储存纹理的路径用于与其它纹理进行比较
};


class Mesh {
public:
        /*  网格数据  */
        std::vector<Vertex> m_vertices;
        std::vector<unsigned int> m_indices;
        std::vector<Texture> m_textures;
        /*  函数  */
        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
        void Draw(Shader &shader);
private:
        /*  渲染数据  */
        unsigned int m_VAO, m_VBO, m_EBO;
        /*  函数  */
        void setupMesh();
};  