#include "character.h"

glm::mat4 PlayerCharacter::matrix(const aiMatrix4x4& value) {
    return glm::transpose(glm::make_mat4(&value.a1));
}

void PlayerCharacter::updateBones(aiNode* node,const aiMatrix4x4& parent,double tick) {
    aiMatrix4x4 local=node->mTransformation;
    auto found=channels.find(node->mName.C_Str());
    if(found!=channels.end()) {
        const aiNodeAnim* channel=found->second;
        aiVector3D scale,position;
        aiQuaternion rotation;
        local.Decompose(scale,rotation,position);
        if(channel->mNumPositionKeys>0) {
            unsigned key=0;
            while(key+1<channel->mNumPositionKeys && channel->mPositionKeys[key+1].mTime<=tick) key++;
            position=channel->mPositionKeys[key].mValue;
            if(key+1<channel->mNumPositionKeys) {
                double interval=channel->mPositionKeys[key+1].mTime-channel->mPositionKeys[key].mTime;
                float blend=float((tick-channel->mPositionKeys[key].mTime)/interval);
                position=position+(channel->mPositionKeys[key+1].mValue-position)*blend;
            }
        }
        if(channel->mNumRotationKeys>0) {
            unsigned key=0;
            while(key+1<channel->mNumRotationKeys && channel->mRotationKeys[key+1].mTime<=tick) key++;
            rotation=channel->mRotationKeys[key].mValue;
            if(key+1<channel->mNumRotationKeys) {
                double interval=channel->mRotationKeys[key+1].mTime-channel->mRotationKeys[key].mTime;
                float blend=float((tick-channel->mRotationKeys[key].mTime)/interval);
                aiQuaternion::Interpolate(rotation,rotation,channel->mRotationKeys[key+1].mValue,blend);
                rotation.Normalize();
            }
        }
        if(channel->mNumScalingKeys>0) scale=channel->mScalingKeys[0].mValue;

        if(std::string(node->mName.C_Str())=="rp_nathan_animated_003_walking_root") position=aiVector3D(0);
        local=aiMatrix4x4(scale,rotation,position);
    }
    if(handPose) {
        std::string name=node->mName.C_Str();
        bool right=name.size()>2 && name.substr(name.size()-2)=="_r";
        bool finger=name.find("index_")!=std::string::npos || name.find("middle_")!=std::string::npos || name.find("ring_")!=std::string::npos || name.find("pinky_")!=std::string::npos;
        if(right && finger) {
            float angle=flareGrip?70.0f:58.0f;
            if(name.find("index_")!=std::string::npos) angle=flareGrip?35.0f:42.0f;
            if(name.find("ring_")!=std::string::npos) angle=flareGrip?75.0f:62.0f;
            if(name.find("pinky_")!=std::string::npos) angle=flareGrip?78.0f:65.0f;
            aiMatrix4x4 curl;
            aiMatrix4x4::RotationZ(glm::radians(angle),curl);
            local=local*curl;
        }
        if(right && name.find("thumb_01")!=std::string::npos) {
            aiMatrix4x4 curl;aiMatrix4x4::RotationY(glm::radians(flareGrip?45.0f:35.0f),curl);local=local*curl;
        }
    }
    aiMatrix4x4 world=parent*local;
    auto bone=boneIndices.find(node->mName.C_Str());
    if(bone!=boneIndices.end()) boneTransforms[bone->second]=world*boneOffsets[bone->second];
    for(unsigned child=0;child<node->mNumChildren;child++) updateBones(node->mChildren[child],world,tick);
}

bool PlayerCharacter::load() {
    scene=importer.ReadFile("assets/nathan/FBX/rp_nathan_animated_003_walking.fbx",
        aiProcess_Triangulate|aiProcess_FlipUVs|aiProcess_GenNormals|aiProcess_LimitBoneWeights);
    if(!scene || scene->mNumAnimations==0) { std::cerr<<"Nathan animation missing\n"; return false; }
    aiMesh* source=nullptr;
    for(unsigned part=0;part<scene->mNumMeshes;part++)
        if(scene->mMeshes[part]->HasBones()) source=scene->mMeshes[part];
    if(!source || source->mNumBones>128) return false;
    struct BoneWeights { glm::ivec4 indices{0}; glm::vec4 weights{0}; };
    std::vector<BoneWeights> weights(source->mNumVertices);
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 low(1e20f),high(-1e20f);
    for(unsigned vertex=0;vertex<source->mNumVertices;vertex++) {
        auto position=source->mVertices[vertex];
        auto normal=source->mNormals[vertex];
        Vertex value;
        value.Position={position.x,position.y,position.z};
        value.Normal={normal.x,normal.y,normal.z};
        value.TexCoords={source->mTextureCoords[0][vertex].x,source->mTextureCoords[0][vertex].y};
        vertices.push_back(value);
        low=glm::min(low,value.Position);high=glm::max(high,value.Position);
    }
    for(unsigned face=0;face<source->mNumFaces;face++)
        for(unsigned corner=0;corner<source->mFaces[face].mNumIndices;corner++)
        indices.push_back(source->mFaces[face].mIndices[corner]);
    for(unsigned bone=0;bone<source->mNumBones;bone++) {
        auto sourceBone=source->mBones[bone];
        boneIndices[sourceBone->mName.C_Str()]=bone;
        boneOffsets.push_back(sourceBone->mOffsetMatrix);
        for(unsigned weight=0;weight<sourceBone->mNumWeights;weight++) {
            auto influence=sourceBone->mWeights[weight];
            auto& vertex=weights[influence.mVertexId];
            for(int slot=0;slot<4;slot++) if(vertex.weights[slot]==0) {
                vertex.indices[slot]=bone;vertex.weights[slot]=influence.mWeight;break;
            }
        }
    }
    for(auto& vertex:weights) {
        float total=vertex.weights.x+vertex.weights.y+vertex.weights.z+vertex.weights.w;
        if(total>0) vertex.weights/=total;
    }
    unsigned texture=loadImage("assets/nathan/FBX/tex/rp_nathan_animated_003_dif.jpg");
    if(!texture) return false;
    mesh=std::make_unique<Mesh>(vertices,indices,std::vector<Texture>{{texture,"texture_diffuse","nathan"}});
    glBindVertexArray(mesh->VAO);
    glGenBuffers(1,&boneBuffer);
    glBindBuffer(GL_ARRAY_BUFFER,boneBuffer);
    glBufferData(GL_ARRAY_BUFFER,weights.size()*sizeof(BoneWeights),weights.data(),GL_STATIC_DRAW);
    glEnableVertexAttribArray(3);
    glVertexAttribIPointer(3,4,GL_INT,sizeof(BoneWeights),(void*)offsetof(BoneWeights,indices));
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,sizeof(BoneWeights),(void*)offsetof(BoneWeights,weights));
    glBindVertexArray(0);
    boneTransforms.resize(source->mNumBones);
    auto animation=scene->mAnimations[0];
    for(unsigned channel=0;channel<animation->mNumChannels;channel++)
        channels[animation->mChannels[channel]->mNodeName.C_Str()]=animation->mChannels[channel];
    low=glm::vec3(1e20f);high=glm::vec3(-1e20f);
    for(int sample=0;sample<8;sample++) {
        updateBones(scene->mRootNode,aiMatrix4x4(),animation->mDuration*sample/8.0);
        for(size_t vertex=0;vertex<vertices.size();vertex++) {
            aiVector3D original(vertices[vertex].Position.x,vertices[vertex].Position.y,vertices[vertex].Position.z);
            aiVector3D position(0);
            for(int slot=0;slot<4;slot++)
                position+=(boneTransforms[weights[vertex].indices[slot]]*original)*weights[vertex].weights[slot];
            low=glm::min(low,glm::vec3(position.x,position.y,position.z));
            high=glm::max(high,glm::vec3(position.x,position.y,position.z));
        }
    }

    normalization=glm::scale(glm::mat4(1),glm::vec3(1.80f/(high.y-low.y)));
    normalization=glm::translate(normalization,glm::vec3(0,-low.y,0));
    std::vector<bool> handBones(source->mNumBones,false);
    for(unsigned bone=0;bone<source->mNumBones;bone++) {
        std::string name=source->mBones[bone]->mName.C_Str();
        bool right=name.size()>2 && name.substr(name.size()-2)=="_r";
        bool arm=name.find("lowerarm")!=std::string::npos || name.find("hand")!=std::string::npos || name.find("thumb")!=std::string::npos || name.find("index")!=std::string::npos || name.find("middle")!=std::string::npos || name.find("ring")!=std::string::npos || name.find("pinky")!=std::string::npos;
        handBones[bone]=right && arm;
        if(right && name.find("hand_r")!=std::string::npos) rightWristBone=bone;
    }
    std::vector<unsigned int> handIndices;
    for(size_t face=0;face<indices.size();face+=3) {
        bool onArm=true;
        for(int corner=0;corner<3;corner++) {
            const BoneWeights& influence=weights[indices[face+corner]];float amount=0;
            for(int slot=0;slot<4;slot++) if(handBones[influence.indices[slot]]) amount+=influence.weights[slot];
            if(amount<.45f) onArm=false;
        }
        if(onArm) for(int corner=0;corner<3;corner++) handIndices.push_back(indices[face+corner]);
    }
    if(handIndices.empty()) {std::cerr<<"Jack hand mesh missing\n";return false;}
    rightHand=std::make_unique<Mesh>(vertices,handIndices,mesh->textures);
    glBindVertexArray(rightHand->VAO);glBindBuffer(GL_ARRAY_BUFFER,boneBuffer);
    glEnableVertexAttribArray(3);glVertexAttribIPointer(3,4,GL_INT,sizeof(BoneWeights),(void*)offsetof(BoneWeights,indices));
    glEnableVertexAttribArray(4);glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,sizeof(BoneWeights),(void*)offsetof(BoneWeights,weights));glBindVertexArray(0);

    return true;
}

void PlayerCharacter::draw(Shader& shader,glm::vec3 feet,float facing) {
    const aiAnimation* animation=scene->mAnimations[0];
    double clipStart=animation->mDuration*0.05;
    double clipEnd=animation->mDuration*0.95;
    double clipLength=clipEnd-clipStart;

    double tick=clipStart+std::fmod(
        walkTime*animation->mTicksPerSecond,
        clipLength
    );
    updateBones(scene->mRootNode,aiMatrix4x4(),tick);
    shader.setInt("animatedCharacter",true);
    for(size_t bone=0;bone<boneTransforms.size();bone++)
        shader.setMat4("bones["+std::to_string(bone)+"]",matrix(boneTransforms[bone]));
    glm::mat4 placement=glm::rotate(glm::translate(glm::mat4(1),feet),facing,glm::vec3(0,1,0));
    shader.setMat4("model",placement*normalization);
    shader.setVec3("baseColor",glm::vec3(1));
    shader.setInt("unlit",false);shader.setInt("hasTexture",true);
    mesh->Draw(shader);
    shader.setInt("animatedCharacter",false);
}

void PlayerCharacter::drawHeldHand(Shader& shader,const glm::mat4& wristPose,bool isFlare) {
    handPose=true;flareGrip=isFlare;
    const aiAnimation* animation=scene->mAnimations[0];
    updateBones(scene->mRootNode,aiMatrix4x4(),.6*animation->mTicksPerSecond);
    handPose=false;
    aiMatrix4x4 inverseOffset=boneOffsets[rightWristBone];inverseOffset.Inverse();
    glm::mat4 wrist=matrix(boneTransforms[rightWristBone]*inverseOffset);
    shader.setInt("animatedCharacter",true);
    for(size_t bone=0;bone<boneTransforms.size();bone++) shader.setMat4("bones["+std::to_string(bone)+"]",matrix(boneTransforms[bone]));
    shader.setMat4("model",wristPose*glm::scale(glm::mat4(1),glm::vec3(normalization[0][0]))*glm::inverse(wrist));
    shader.setVec3("baseColor",glm::vec3(1));shader.setInt("hasTexture",true);shader.setInt("unlit",false);shader.setInt("radioBody",false);
    rightHand->Draw(shader);shader.setInt("animatedCharacter",false);
}
