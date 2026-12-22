#pragma once
#include "models.h"

struct PlayerCharacter {
    Assimp::Importer importer;
    const aiScene* scene=nullptr;
    std::unique_ptr<Mesh> mesh,rightHand;
    bool handPose=false; bool flareGrip=false;
    unsigned int rightWristBone=0;
    std::vector<aiMatrix4x4> boneOffsets,boneTransforms;
    std::map<std::string,unsigned int> boneIndices;
    std::map<std::string,const aiNodeAnim*> channels;
    glm::mat4 normalization{1};
    unsigned int boneBuffer=0;
    float walkTime=.6f;
    glm::mat4 matrix(const aiMatrix4x4& value);
    void updateBones(aiNode* node,const aiMatrix4x4& parent,double tick);
    bool load();
    void draw(Shader& shader,glm::vec3 feet,float facing);
    void drawHeldHand(Shader& shader,const glm::mat4& wristPose,bool isFlare=false);
};
