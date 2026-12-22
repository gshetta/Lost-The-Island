#pragma once
#include "common.h"

std::string lower(std::string value);
std::string textureKey(std::string value);
unsigned int loadImage(const fs::path& path);
extern unsigned int radioLCDMask;
extern glm::vec4 radioLCDAtlas;

struct SceneAsset {
    std::vector<std::unique_ptr<Mesh>> meshes;
    std::map<std::string,unsigned int> textureCache;
    std::vector<std::string> meshNames;
    std::vector<glm::vec3> meshTints;
    std::vector<glm::mat4> partTransforms;
    bool radioScreen=false;
    glm::mat4 model{1};
    glm::vec3 size{0};
    void load(const fs::path& assetFolder, bool appleComputer, const std::string& modelFile="");
    void draw(Shader& shader, const glm::mat4& placement);
};
