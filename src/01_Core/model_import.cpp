#include "game.h"

void SceneAsset::load(const fs::path& assetFolder, bool appleComputer, const std::string& modelFile) {
    fs::path folder=assetFolder;
    fs::path modelPath;
    std::vector<fs::path> colorImages;
    for (const auto& item : fs::recursive_directory_iterator(folder)) {
        std::string extension=lower(item.path().extension().string());
        if ((extension==".fbx" || extension==".dae" || (extension==".obj" || extension==".glb")) && modelPath.empty() &&
            (modelFile.empty() || item.path().filename()==modelFile)) modelPath=item.path();
        if (assetFolder.filename()=="metal-bunk-bed" && extension==".obj") modelPath=item.path();
        std::string name=lower(item.path().filename().string());

        bool colorImage=extension==".png" || extension==".jpg" || extension==".jpeg" || extension==".tga";
        for(const std::string& dataMap:{"normal","roughness","metallic","smoothness",
                "ambientocclusion","_ao","opacity","emissive","height","specular","@channels","reference"})
        if(name.find(dataMap)!=std::string::npos) colorImage=false;
        if(colorImage) colorImages.push_back(item.path());
    }

    bool recordPlayer=assetFolder.filename()=="vinyl-record-player";
    Assimp::Importer importer;
    if(recordPlayer || assetFolder.filename()=="supply-crate" || assetFolder.filename()=="metal-suitcase" || assetFolder.filename()=="flare-gun") importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY,true);
    const aiScene* scene=importer.ReadFile(modelPath.string(),
        aiProcess_Triangulate|aiProcess_FlipUVs|aiProcess_GenNormals);
    if(scene && recordPlayer) {
        meshNames.resize(scene->mNumMeshes);
        std::function<void(aiNode*)> readParts=[&](aiNode* node) {
            for(unsigned int i=0;i<node->mNumMeshes;i++)
                meshNames[node->mMeshes[i]]=node->mName.C_Str();
            if(std::string(node->mName.C_Str())=="Vinyl.002") {
                node->mTransformation=aiMatrix4x4(
                    2.54f,0,0,28,
                    0,0,2.54f,10,
                    0,-2.54f,0,5,
                    0,0,0,1);
            }
            for(unsigned int i=0;i<node->mNumChildren;i++) readParts(node->mChildren[i]);
        };
        readParts(scene->mRootNode);
    }
    if(scene) scene=importer.ApplyPostProcessing(aiProcess_PreTransformVertices);
    if (scene) {
        glm::vec3 minimum(std::numeric_limits<float>::max());
        glm::vec3 maximum(std::numeric_limits<float>::lowest());
        for (unsigned int i=0;i<scene->mNumMeshes;i++) {
            aiMesh* source=scene->mMeshes[i];
            if(!recordPlayer) meshNames.push_back(source->mName.C_Str());
            partTransforms.push_back(glm::mat4(1));
            aiMaterial* material=scene->mMaterials[source->mMaterialIndex];
            aiString materialName;
            material->Get(AI_MATKEY_NAME,materialName);
            aiString reference;
            material->GetTexture(aiTextureType_DIFFUSE,0,&reference);
            std::string referenceName=reference.C_Str();
            std::replace(referenceName.begin(),referenceName.end(),'\\','/');
            referenceName=fs::path(referenceName).filename().string();
            fs::path chosen;
            for (const auto& image : colorImages)
                if (lower(image.filename().string())==lower(referenceName) ||
                lower(image.stem().string())==lower(fs::path(referenceName).stem().string()) ||
                lower(referenceName).find(lower(image.filename().string()))!=std::string::npos)
            {chosen=image;break;}
            if (chosen.empty()) {
                std::string key=textureKey(materialName.C_Str());
                if(recordPlayer) {
                    if(key=="vinylplyer") key="vinylplayer";
                    else if(key=="albumcover") key="album";
                    else if(key=="album") key="vinyl";
                }
                if (appleComputer) {
                    const std::map<std::string,std::string> apple = {
                        {"wire","wire"},{"wplasticm","wplasticm"},{"bplasticc","bplasticc"},
                        {"wplasticd","wplasicd"},{"wplasicd","wplasicd"},{"wplasticc","wpalsicc"},
                        {"wpalsicc","wpalsicc"},{"key","key"},{"bcover","bcover"},
                        {"mk","mk"},{"monitor","monitor"},{"misk","misk"}};
                    for(const auto& entry:apple) if(key.find(entry.first)!=std::string::npos) {key="apple2"+entry.second;break;}
                }
                for (const auto& image : colorImages) {
                    std::string imageKey=textureKey(image.stem().string());
                    if (!key.empty() && imageKey==key) {chosen=image;break;}
                    if (chosen.empty() && !key.empty() && imageKey.find(key)!=std::string::npos)
                        chosen=image;
                }
                if (chosen.empty() && colorImages.size()==1) chosen=colorImages[0];
            }
            unsigned int texture=0;
            if(!chosen.empty()) {
                auto found=textureCache.find(chosen.string());
                if(found!=textureCache.end()) texture=found->second;
                else {texture=loadImage(chosen);textureCache[chosen.string()]=texture;}
            }

            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;
            std::vector<Texture> textures;
            for(unsigned int j=0;j<source->mNumVertices;j++) {
                Vertex vertex;
                vertex.Position={source->mVertices[j].x,source->mVertices[j].y,source->mVertices[j].z};
                vertex.Normal={source->mNormals[j].x,source->mNormals[j].y,source->mNormals[j].z};
                vertex.TexCoords={0,0};
                if(source->HasTextureCoords(0)) vertex.TexCoords={source->mTextureCoords[0][j].x,source->mTextureCoords[0][j].y};
                if(!recordPlayer || meshNames[i]=="Vinyl_Player_Base") {
                    minimum=glm::min(minimum,vertex.Position);
                    maximum=glm::max(maximum,vertex.Position);
                }
                vertices.push_back(vertex);
            }
            for(unsigned int j=0;j<source->mNumFaces;j++)
                for(unsigned int k=0;k<source->mFaces[j].mNumIndices;k++) indices.push_back(source->mFaces[j].mIndices[k]);
            if(texture) {textures.push_back({texture,"texture_diffuse",chosen.string()});}
            glm::vec3 tint(1);
            if(std::string(materialName.C_Str())=="RedValve") tint=glm::vec3(1.0f,.055f,.025f);
            meshTints.push_back(tint);
            meshes.push_back(std::make_unique<Mesh>(vertices,indices,textures));
        }
        glm::vec3 dimensions=maximum-minimum;
        float extent=std::max(dimensions.x,std::max(dimensions.y,dimensions.z));
        if(extent<.0001f) extent=1;
        size=dimensions*(3.5f/extent);

        model=glm::scale(glm::mat4(1),glm::vec3(3.5f/extent));
        model=glm::translate(model,-(maximum+minimum)*.5f);
    } else std::cerr<<importer.GetErrorString()<<"\n";
}

