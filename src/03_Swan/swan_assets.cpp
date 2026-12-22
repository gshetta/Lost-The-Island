#include "game.h"

bool Game::loadSwanAssets() {
    loosePaper.load("assets/swan-loose-props",false,"paper.obj");
    looseBook.load("assets/swan-loose-props",false,"book.obj");
    metalMug.load("assets/swan-loose-props",false,"mug.obj");
    smokeQuad.load("assets/swan-loose-props",false,"smoke.obj");
    if(loosePaper.meshes.empty() || looseBook.meshes.empty() || metalMug.meshes.empty() || smokeQuad.meshes.empty()) return false;
    deskLamp.load("assets/desk-lamp",false,"Lamp.fbx");
    officeChair.load("assets/leather-office-chair",false,"Chair.fbx");
    bookshelf.load("assets/bookshelf-dark-wood-w-books",false,"bookshelf_dark.fbx");
    for(SceneAsset* asset:{&deskLamp,&officeChair,&bookshelf}) {
        if(asset->meshes.empty() || asset->size.y<=0) return false;
        for(auto& mesh:asset->meshes) if(mesh->textures.empty()) {
            std::cerr<<"Missing furniture texture\n";
            return false;
        }
    }
    bunkerDoor.load("assets/bunker-door",false);
    filmProjector.load("assets/classic-movie-projector",false,"Projector.fbx");
    pipeAssembly.load("assets/steampunk-pipes-and-valves",false,"SwanPipeAssembly.fbx");
    if(bunkerDoor.meshes.empty() || filmProjector.meshes.empty() || pipeAssembly.meshes.empty()) return false;
    for(SceneAsset* asset:{&bunkerDoor,&filmProjector,&pipeAssembly})
        for(auto& mesh:asset->meshes) if(mesh->textures.empty()) {
        std::cerr<<"Missing corner asset texture\n";
        return false;
    }
    std::vector<Vertex> bunkerFrameVertices,bunkerLeafVertices,bunkerWheelVertices;
    std::vector<unsigned int> bunkerFrameIndices,bunkerLeafIndices,bunkerWheelIndices;
    for(auto& mesh:bunkerDoor.meshes) {
        for(size_t face=0;face<mesh->indices.size();face+=3) {
            Vertex triangle[3];
            bool wheelFace=true,leafFace=true;
            for(int corner=0;corner<3;corner++) {
                triangle[corner]=mesh->vertices[mesh->indices[face+corner]];
                triangle[corner].Position=glm::vec3(bunkerDoor.model*glm::vec4(triangle[corner].Position,1));
                glm::vec3 point=triangle[corner].Position;
                if(point.x<.14f || point.y<-.50f || point.y>.12f || point.z<-.41f || point.z>.22f) wheelFace=false;
                if(point.x<-.16f || std::abs(point.y)>1.55f || point.z<-.80f || point.z>.63f) leafFace=false;
            }
            for(int corner=0;corner<3;corner++) {
                if(wheelFace) {
                    bunkerWheelIndices.push_back(unsigned(bunkerWheelVertices.size()));
                    bunkerWheelVertices.push_back(triangle[corner]);
                } else if(leafFace) {
                    bunkerLeafIndices.push_back(unsigned(bunkerLeafVertices.size()));
                    bunkerLeafVertices.push_back(triangle[corner]);
                } else {
                    bunkerFrameIndices.push_back(unsigned(bunkerFrameVertices.size()));
                    bunkerFrameVertices.push_back(triangle[corner]);
                }
            }
        }
    }
    if(bunkerFrameVertices.empty() || bunkerLeafVertices.empty() || bunkerWheelVertices.empty()) return false;
    bunkerFrame=Mesh(bunkerFrameVertices,bunkerFrameIndices,bunkerDoor.meshes[0]->textures);
    bunkerLeaf=Mesh(bunkerLeafVertices,bunkerLeafIndices,bunkerDoor.meshes[0]->textures);
    bunkerWheel=Mesh(bunkerWheelVertices,bunkerWheelIndices,bunkerDoor.meshes[0]->textures);
    for(int panel=0;panel<3;panel++) {
        if(panel>0) controlPanels[panel].textureCache=controlPanels[0].textureCache;
        controlPanels[panel].load("assets/vintage-industrial-control-panels",false,
            "panel"+std::to_string(panel)+".fbx");
        if(controlPanels[panel].meshes.empty() || controlPanels[panel].size.y<=0) {
            std::cerr<<"Cannot load control panel "<<panel<<"\n";
            return false;
        }
        for(auto& mesh:controlPanels[panel].meshes) if(mesh->textures.empty()) {
            std::cerr<<"Missing control panel texture\n";
            return false;
        }
    }
    bunkBed.load("assets/metal-bunk-bed",false);
    tapeRecorder.load("assets/reel-to-reel-tape-recorder",false);
    if(bunkBed.meshes.empty() || tapeRecorder.meshes.empty()) return false;
    computer.load("assets/apple-ii-computer",true);
    clock.load("assets/countdown-clock-the-swan-hatch",false);
    blastWall.load("assets/corrugated-metal-wall",false);
    if(blastWall.meshes.empty() || blastWall.meshes[0]->textures.empty()) {
        std::cerr<<"Cannot load textured blast wall\n";
        return false;
    }
    mapTexture=loadImage("assets/corrugated-metal-wall/swan-map-reference.png");
    if(!mapTexture) return false;
    recordPlayer.load("assets/vinyl-record-player",false);
    if(recordPlayer.meshes.size()!=6 || recordPlayer.meshNames.size()!=6) {
        std::cerr<<"Missing record player parts\n";
        return false;
    }
    for(auto& mesh:recordPlayer.meshes) if(mesh->textures.empty()) {
        std::cerr<<"Missing record player texture\n";
        return false;
    }
    cupboard.load("assets/medicine-wall-cupboard-hospital",false);
    if(cupboard.meshes.empty()) return false;
    std::vector<Vertex> cupboardBodyVertices,cupboardDoorVertices;
    std::vector<unsigned int> cupboardBodyIndices,cupboardDoorIndices;
    for(auto& mesh:cupboard.meshes) {
        for(size_t face=0;face<mesh->indices.size();face+=3) {
            Vertex triangle[3];
            bool doorFace=true;
            for(int corner=0;corner<3;corner++) {
                triangle[corner]=mesh->vertices[mesh->indices[face+corner]];
                triangle[corner].Position=glm::vec3(cupboard.model*glm::vec4(triangle[corner].Position,1));
                glm::vec3 position=triangle[corner].Position;
                if(position.z<.59f || std::abs(position.x)>1.08f || std::abs(position.y)>1.54f)
                    doorFace=false;
            }
            for(int corner=0;corner<3;corner++) {
                if(doorFace) {
                    cupboardDoorIndices.push_back(unsigned(cupboardDoorVertices.size()));
                    cupboardDoorVertices.push_back(triangle[corner]);
                } else {
                    cupboardBodyIndices.push_back(unsigned(cupboardBodyVertices.size()));
                    cupboardBodyVertices.push_back(triangle[corner]);
                }
            }
        }
    }
    if(cupboardDoorVertices.empty() || cupboardBodyVertices.empty()) {
        std::cerr<<"Cannot separate cupboard door\n";
        return false;
    }
    cupboardBody=Mesh(cupboardBodyVertices,cupboardBodyIndices,cupboard.meshes[0]->textures);
    cupboardDoor=Mesh(cupboardDoorVertices,cupboardDoorIndices,cupboard.meshes[0]->textures);

    if(computer.meshes.empty() || clock.meshes.empty()){std::cerr<<"Missing model\n";return false;}
    return true;
}
