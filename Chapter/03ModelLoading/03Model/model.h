#pragma once

#include <assimp/scene.h>

#include "mesh.h"
#include "shader.h"


unsigned int TextureFromFile(const char *path, const std::string &directory, bool gamma = false);

class Model 
{
public:
        /*  函数   */
        Model(const char *path);

        void Draw(Shader shader);   
private:
        /*  模型数据  */
        std::vector<Mesh> meshes;
        std::string directory;

        std::vector<Texture> textures_loaded;
        /*  函数   */
        void loadModel(std::string path);
        void processNode(aiNode *node, const aiScene *scene);
        Mesh processMesh(aiMesh *mesh, const aiScene *scene);
        std::vector<Texture> loadMaterialTextures(aiMaterial *mat, aiTextureType type, 
                                        std::string typeName);
};