#include "game.h"

void Game::initializePropMeshes(const std::vector<Vertex>& cubeVertices,const std::vector<unsigned int>& cubeIndices) {
    auto makeSupplyCan=[&](unsigned int texture) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        const int segments=32;

        for(int i=0;i<=segments;i++) {
            float u=float(i)/segments;
            float a=u*6.2831853f;

            for(int top=0;top<2;top++) {
                Vertex v{};
                v.Position={
                    .5f*std::cos(a),
                    top?.5f:-.5f,
                    .5f*std::sin(a)
                };
                v.Normal={std::cos(a),0,std::sin(a)};
                v.TexCoords={u,1.0f-float(top)};
                vertices.push_back(v);
            }
        }

        for(int i=0;i<segments;i++) {
            unsigned int k=i*2;
            indices.insert(indices.end(),
                {k,k+1,k+3,k,k+3,k+2});
        }

        std::vector<Texture> textures={
            {texture,"texture_diffuse","dharma-label"}
        };

        return std::make_unique<Mesh>(
            vertices,indices,textures
        );
    };

    const char* supplyLabels[]={
        "beans","tuna","corn","peaches",
        "soup","fruit","beer","cereal","oats"
    };

    for(int i=0;i<9;i++) {
        supplyTextures[i]=loadImage(
            fs::path("assets/dharma-supplies")/
            (std::string(supplyLabels[i])+".png")
        );

        supplyCans.push_back(
            makeSupplyCan(supplyTextures[i])
        );
    }


    std::vector<Vertex> packageVertices=cubeVertices;

    for(Vertex& vertex:packageVertices) {
        vertex.TexCoords.x/=6.0f;
        vertex.TexCoords.y=
        1.0f-vertex.TexCoords.y/6.0f;
    }

    supplyPackage=Mesh(
        packageVertices,
        cubeIndices,
        {{supplyTextures[7],"texture_diffuse","package"}}
    );


    evidenceTextures[0]=loadImage("assets/marshal-evidence/folder.png");
    evidenceTextures[1]=loadImage("assets/marshal-evidence/report.png");
    evidenceTextures[2]=loadImage("assets/marshal-evidence/document.png");
    evidenceTextures[3]=loadImage("assets/marshal-evidence/passport.png");

    evidencePackage=Mesh(
        packageVertices,cubeIndices,
        {{evidenceTextures[0],"texture_diffuse","evidence"}}
    );

    std::vector<Vertex> capVertices;
    std::vector<unsigned int> capIndices;

    for(int side=0;side<2;side++) {
        unsigned int first=unsigned(capVertices.size());
        float y=side?.5f:-.5f;

        Vertex center{};
        center.Position={0,y,0};
        center.Normal={0,side?1.0f:-1.0f,0};
        center.TexCoords={.5f,.5f};
        capVertices.push_back(center);

        for(int i=0;i<=32;i++) {
            float a=i*6.2831853f/32.0f;
            Vertex v{};
            v.Position={
                .5f*std::cos(a),y,.5f*std::sin(a)
            };
            v.Normal=center.Normal;
            v.TexCoords={.5f,.5f};
            capVertices.push_back(v);
        }

        for(unsigned int i=0;i<32;i++) {
            if(side)
                capIndices.insert(capIndices.end(),
                {first,first+i+2,first+i+1});
            else
                capIndices.insert(capIndices.end(),
                {first,first+i+1,first+i+2});
        }
    }

    std::vector<Texture> noSupplyTextures;
    supplyCaps=Mesh(
        capVertices,capIndices,noSupplyTextures
    );

    const unsigned int loadedMedicalTextures[]={
        loadImage("assets/dharma-medical/vaccine.png"),
        loadImage("assets/dharma-medical/serum.png"),
        loadImage("assets/dharma-medical/tablets.png"),
        loadImage("assets/dharma-medical/medicine.png"),
        loadImage("assets/dharma-medical/firstaid.png")
    };

    std::copy_n(loadedMedicalTextures,5,medicalTextures);
    for(int i=0;i<5;i++) {
        medicalBottles.push_back(
            makeSupplyCan(medicalTextures[i])
        );
    }

}
