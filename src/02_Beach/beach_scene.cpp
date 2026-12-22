#include "game.h"
#include "game_audio.h"

bool Game::loadBeach() {
    beachJungle.load("assets/beach-jungle",false,"JungleEdge.fbx");
    blackRock.load("assets/black-rock",false,"texture.glb");

    if(blackRock.meshes.empty()) {
        std::cerr<<"BLACK ROCK: Import failed\n";
    }
    beachPlane.load("assets/plane-crash",false,"PlanePreview.fbx");

    buildPlaneCollision(beachPlane);
    blueShelter.load("assets/survivor-shelter",false,"SurvivorShelter.fbx");
    whiteShelter.load("assets/survivor-shelter-white",false,"WhiteSurvivorShelter.fbx");
    greyShelter.load("assets/survivor-shelter-lean-to",false,"GreyLeanToShelter.fbx");
    beachCrate.load("assets/supply-crate",false,"Open Lid.fbx");

    beachRadio.load("assets/portable-radio",false,"r_render.fbx");
    beachSuitcase.load("assets/metal-suitcase",false,"HingedSuitcase.fbx");

    beachFlare.load("assets/flare-gun",false,"FlareGun.fbx");

    unsigned int cleanCase=loadImage("assets/metal-suitcase/textures/metal_suitcase_clean_BaseColor.png");
    for(auto& mesh:beachSuitcase.meshes) {
        mesh->textures.clear();mesh->textures.push_back({cleanCase,"texture_diffuse","clean-case"});
    }
    auto& source=*beachRadio.meshes[0];
    std::vector<Vertex> body,knob,antenna;
    std::vector<unsigned int> bodyIndices,knobIndices,antennaIndices;
    glm::vec3 low(1e20f),high(-1e20f);
    glm::vec3 antennaLow(1e20f),antennaHigh(-1e20f);
    for(size_t face=0;face<source.indices.size();face+=3) {
        bool onKnob=true,onAntenna=true;
        for(int corner=0;corner<3;corner++) {
            glm::vec3 point=glm::vec3(beachRadio.model*glm::vec4(source.vertices[source.indices[face+corner]].Position,1));
            if(point.x<-.57f || point.x>-.36f || point.y<.51f || point.y>.66f || point.z<-.07f || point.z>.14f) onKnob=false;
            if(point.x<.24f || point.x>.47f || point.y<.54f || point.z<-.08f || point.z>.15f) onAntenna=false;
        }
        for(int corner=0;corner<3;corner++) {
            Vertex vertex=source.vertices[source.indices[face+corner]];
            if(onAntenna) {
                antennaIndices.push_back(unsigned(antenna.size()));antenna.push_back(vertex);
                antennaLow=glm::min(antennaLow,vertex.Position);antennaHigh=glm::max(antennaHigh,vertex.Position);
            } else if(onKnob) {
                knobIndices.push_back(unsigned(knob.size()));knob.push_back(vertex);
                low=glm::min(low,vertex.Position);high=glm::max(high,vertex.Position);
            } else { bodyIndices.push_back(unsigned(body.size()));body.push_back(vertex); }
        }
    }
    if(knob.empty()) { std::cerr<<"Radio knob not found\n"; return false; }
    radioKnobPivot=(low+high)*.5f;
    if(antenna.empty()) { std::cerr<<"Radio antenna not found\n";return false; }
    radioAntennaBase={(antennaLow.x+antennaHigh.x)*.5f,antennaLow.y,(antennaLow.z+antennaHigh.z)*.5f};
    auto textures=source.textures;
    beachRadio.meshes.clear();
    beachRadio.meshes.push_back(std::make_unique<Mesh>(body,bodyIndices,textures));
    beachRadio.meshes.push_back(std::make_unique<Mesh>(knob,knobIndices,textures));
    beachRadio.meshes.push_back(std::make_unique<Mesh>(antenna,antennaIndices,textures));

    beachRadio.partTransforms.assign(3,glm::mat4(1));beachRadio.meshTints.assign(3,glm::vec3(1));beachRadio.radioScreen=true;
    glGenTextures(1,&beachRadioTexture);glBindTexture(GL_TEXTURE_2D,beachRadioTexture);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,512,352,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glGenFramebuffers(1,&beachRadioFBO);glBindFramebuffer(GL_FRAMEBUFFER,beachRadioFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,beachRadioTexture,0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) return false;
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    beachSand=loadImage("assets/beach-surfaces/CoastSand_BaseColor.jpg");
    int crateLids=0,caseLids=0;
    for(const std::string& name:beachCrate.meshNames) if(lower(name).find("lid")!=std::string::npos) crateLids++;
    for(const std::string& name:beachSuitcase.meshNames) if(name.find("CaseLid")!=std::string::npos) caseLids++;

    if(crateLids==0 || caseLids==0 || beachRadio.meshes.size()!=3) {std::cerr<<"Missing beach animation parts\n";return false;}
    return true;
}

int Game::beachFrame(double now,float deltaTime) {
    if(!beachLoaded) {
        if(!loadBeach()) return 1;
        beachLoaded=true;playerPos=beachPos;yaw=beachYaw;pitch=beachPitch;
        lastFrame=glfwGetTime();deltaTime=0;
    }
    glm::vec3 forward,right;
    moveBeach(deltaTime,forward,right);
    beachLightKeys();
    beachCameraKeys();
    tickBeachHorror(deltaTime);
    if(beachAnimationCheck) {
        deltaTime=.2f;
        if(beachInteraction<0 && checkedBeachObjects<4) {
            playerPos=beachTargets[checkedBeachObjects]+glm::vec3(0,0,1.8f);playerPos.y=1.65f;
            yaw=0;pitch=std::atan2(beachTargets[checkedBeachObjects].y-playerPos.y,1.8f);
            interactionRequested=true;
        }
        if(beachInteraction<0 && checkedBeachObjects==4) {
            GLenum error=glGetError();bool passed=error==GL_NO_ERROR;
            std::cout<<"BEACH CHECK GL ERROR "<<error<<" MOTION "<<beachMotionSeen[0]<<beachMotionSeen[1]<<beachMotionSeen[2]<<beachMotionSeen[3]<<std::endl;
            for(bool seen:beachMotionSeen) passed=passed && seen;
            std::cout<<"BEACH ANIMATION CYCLES CHECK: "<<passed<<std::endl;
            return passed?0:1;
        }
    }
    int nearbyBeachObject=updateBeachInteractions(deltaTime);
    float heldBlend=0,heldAim=0;
    if(beachInteraction==1 || beachInteraction==3) {
        heldBlend=std::clamp(beachInteractionTime/.65f,0.0f,1.0f);
        float returnStart=beachDurations[beachInteraction]-.65f;
        if(beachInteractionTime>returnStart) heldBlend=std::clamp((beachDurations[beachInteraction]-beachInteractionTime)/.65f,0.0f,1.0f);
        heldBlend=heldBlend*heldBlend*(3-2*heldBlend);
        if(beachInteraction==3) heldAim=glm::radians(55.0f)*std::clamp(beachInteractionTime/.7f,0.0f,1.0f);
    }
    glm::vec3 heldDirection=forward*std::cos(heldAim)+glm::vec3(0,std::sin(heldAim),0);
    glm::vec3 heldRadioPosition=playerPos+forward*.54f+right*.13f+glm::vec3(0,-.18f,0);
    glm::vec3 heldFlarePosition=playerPos+heldDirection*.62f+right*.10f+glm::vec3(0,-.17f,0);
    glm::vec3 cameraPos,target,up;
    beachCamera(forward,right,heldDirection,cameraPos,target,up);

    int width,height;glfwGetFramebufferSize(window,&width,&height);
    if(width<=0 || height<=0) return -1;
    gameAudio->beach(
        now,deltaTime,playerPos.z,
        glm::distance(playerPos,campfirePosition),
        horrorActive,horrorTime,
        beachInteraction,beachInteractionTime
    );

    drawRadioDisplay();
    glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,width,height);
    glClearColor(.53f,.70f,.76f,1);
    if(horrorActive) glClearColor(.06f,.085f,.09f,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);shader.use();
    glm::mat4 projection=glm::perspective(glm::radians(58.0f),float(width)/height,.05f,350.0f);
    if(cameraView!=CameraView::Perspective &&
        beachInteraction<0) {
        float requiredHalfWidth=32.0f;
        float requiredHalfHeight=18.0f;

        if(cameraView==CameraView::Top) {
            requiredHalfWidth=32.0f;
            requiredHalfHeight=55.0f;
        } else if(cameraView==CameraView::Side) {
            requiredHalfWidth=55.0f;
            requiredHalfHeight=18.0f;
        }

        float aspect=float(width)/height;

        float halfHeight=std::max(
            requiredHalfHeight,
            requiredHalfWidth/aspect
        );

        float halfWidth=halfHeight*aspect;

        projection=glm::ortho(
            -halfWidth,halfWidth,
            -halfHeight,halfHeight,
            .1f,350.0f
        );
    }
    // The view matrix maps world coordinates into the camera reference system.
    shader.setMat4("projection",projection);shader.setMat4("view",glm::lookAt(cameraPos,target,up));
    shader.setInt("radioDisplay",6);shader.setInt("radioLCDMask",7);
    glActiveTexture(GL_TEXTURE6);glBindTexture(GL_TEXTURE_2D,beachRadioTexture);
    glActiveTexture(GL_TEXTURE7);glBindTexture(GL_TEXTURE_2D,radioLCDMask);glActiveTexture(GL_TEXTURE0);
    glUniform4fv(glGetUniformLocation(shader.ID,"radioLCDAtlas"),1,&radioLCDAtlas[0]);
    shader.setFloat("swanPowerLoss",0);
    shader.setFloat("swanMapGlow",0);
    shader.setFloat("swanSurge",0);
    shader.setInt("swanGhost",false);
    shader.setInt("beachAtmosphere",true);
    shader.setVec3("beachCameraPosition",cameraPos);
    shader.setVec3("viewPos",cameraPos);
    shader.setVec3("beachFogOrigin",playerPos);
    shader.setFloat(
        "beachStormStrength",
        beachHorrorAmount
    );

    float cinematicTime;
    bool monsterWindow;
    updateBeachHorror(deltaTime,cinematicTime,monsterWindow);
    applyBeachLighting(now,cameraPos);
    drawBeachEnvironment(now,cameraPos,target,up);
    glm::mat4 heldFlarePose=drawBeachInteractions(heldBlend,heldAim,heldRadioPosition,heldFlarePosition);
    if(beachInteraction<0 && (cameraView!=CameraView::Perspective || (thirdPerson && cameraClearOfPlayer(cameraPos,playerPos)))) jack.draw(shader,{playerPos.x,0,playerPos.z},playerFacing);
    drawBeachHorror(cinematicTime,monsterWindow,cameraPos,target,up);
    drawFlareTrail(heldFlarePose,cameraPos,target,up);
    drawBeachHUD(nearbyBeachObject);
    shader.setInt("unlit",false);glEnable(GL_DEPTH_TEST);glfwSwapBuffers(window);return -1;
}
