#include "model.h"
#include "glm/ext/vector_float3.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <format>
#include <iostream>
#include <string_view>
#include <utility>
#include "mesh.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Model::Model(const char *path)
{
        loadModel(path);
}

void Model::Draw(Shader shader)
{
        for(auto& mesh : meshes)
        {
                mesh.Draw(shader);
        }
}

void Model::loadModel(std::string path)
{
        Assimp::Importer import;
        const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);    

        if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) 
        {
                std::cerr << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
                return;
        }
        directory = path.substr(0, path.find_last_of('/'));

        meshes.reserve(scene->mRootNode->mNumMeshes);
        processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode *node, const aiScene *scene)
{
        // 处理节点所有的网格（如果有的话）
        for(unsigned int i = 0; i < node->mNumMeshes; i++)
        {
                aiMesh *mesh = scene->mMeshes[node->mMeshes[i]]; 
                meshes.push_back(processMesh(mesh, scene));         
        }
        // 接下来对它的子节点重复这一过程
        for(unsigned int i = 0; i < node->mNumChildren; i++)
        {
                processNode(node->mChildren[i], scene);
        }
}

Mesh Model::processMesh(aiMesh *mesh, const aiScene *scene)
{
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        vertices.reserve(mesh->mNumVertices);
        for(unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
                Vertex vertex;
                // 处理顶点位置、法线和纹理坐标

                glm::vec3 vector = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z); 
                vertex.Position = vector;

                if (mesh->HasNormals())
                {
                        vector = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
                        vertex.Normal = vector;
                }


                if(mesh->mTextureCoords[0]) // 网格是否有纹理坐标？
                {
                        const glm::vec2 vec = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
                        vertex.TexCoords = vec;
                }
                else
                        vertex.TexCoords = glm::vec2(0.0f, 0.0f);
                
                vertices.emplace_back(std::move(vertex));
        }
        // 处理索引
        indices.reserve(mesh->mNumFaces);
        for(unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
                const aiFace face = mesh->mFaces[i];
                for(unsigned int j = 0; j < face.mNumIndices; j++)
                        indices.push_back(face.mIndices[j]);
        }
        // 处理材质
        if(mesh->mMaterialIndex >= 0)
        {
                aiMaterial * const material = scene->mMaterials[mesh->mMaterialIndex];
                const std::vector<Texture> diffuseMaps = loadMaterialTextures(material, 
                                                        aiTextureType_DIFFUSE, "texture_diffuse");
                
                const std::vector<Texture> specularMaps = loadMaterialTextures(material, 
                                                        aiTextureType_SPECULAR, "texture_specular");

                // 3. normal maps
                const std::vector<Texture> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
                
                // 4. height maps
                const std::vector<Texture> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT, "texture_height");
                

                textures.reserve(diffuseMaps.size() + specularMaps.size() + normalMaps.size() + heightMaps.size());
                textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
                textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
                textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
                textures.insert(textures.end(), heightMaps.begin(), heightMaps.end());
        }

        return Mesh(vertices, indices, textures);
}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial *mat, aiTextureType type, 
                                        std::string typeName)
{
        std::vector<Texture> textures;
        const auto count = mat->GetTextureCount(type);        
        textures.reserve(count);
        for(unsigned int i = 0; i < count; i++)
        {
                aiString str;
                mat->GetTexture(type, i, &str);
                
                /// check if texture was loaded before and if so, continue to next iteration: skip loading a new texture
                bool skip = false;
                for(const auto& tex : textures_loaded) 
                {
                        std::string_view a = tex.path.C_Str();
                        std::string_view b = str.C_Str();
                        if(a == b)
                        {
                                textures.push_back(tex);
                                skip = true; // a texture with the same filepath has already been loaded, continue to next one. (optimization)
                                break;
                        }
                }

                if (skip)
                        continue;
                
                /// 此纹理还没有被加载过
                const Texture t = Texture{typeName, TextureFromFile(str.C_Str(), directory), str};
                textures_loaded.push_back(t);
                textures.emplace_back(std::move(t));
        }
        return textures; 
}




unsigned int TextureFromFile(const char *path, const std::string &directory, bool gamma)
{
    const auto filename = std::format("{}/{}", directory, path);

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cerr << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}