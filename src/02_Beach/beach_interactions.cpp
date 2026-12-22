#include "game.h"

int Game::updateBeachInteractions(float deltaTime) {
    const float interactionRanges[]={2.6f,2.3f,2.7f,2.1f};
    const float interactionAngles[]={48.0f,38.0f,42.0f,36.0f};
    int nearbyBeachObject=-1;float nearbyDistance=3;
    for(int object=0;object<4;object++) {
        float distance=glm::distance(playerPos,beachTargets[object]);
        if(canInteract(playerPos,lookDirection(yaw,pitch),beachTargets[object],interactionRanges[object],interactionAngles[object]) && distance<nearbyDistance) {
            nearbyDistance=distance;nearbyBeachObject=object;
        }
    }
    if(interactionRequested && (beachInteraction==1 || beachInteraction==2)) interactionClosing=true;
    if(interactionRequested && beachInteraction<0 && nearbyBeachObject>=0) {
        interactionClosing=false;
        beachInteraction=nearbyBeachObject;beachInteractionTime=0;

        if(beachAnimationCheck) checkedBeachObjects++;
        beachInteractionTarget=beachTargets[beachInteraction];
    }
    interactionRequested=false;
    if(heldRadioPreview) {beachInteraction=1;beachInteractionTime=4.0f;}
    if(heldFlarePreview) {beachInteraction=3;beachInteractionTime=1.4f;}
    if(beachInteraction>=0) {
        beachInteractionTime+=deltaTime;
        const float holdTimes[]={0.0f,6.6f,6.2f,0.0f};
        bool inspect=beachInteraction==1 || beachInteraction==2;
        if(inspect && !interactionClosing && !beachAnimationCheck)
            beachInteractionTime=std::min(beachInteractionTime,holdTimes[beachInteraction]);
        if(beachInteractionTime>=beachDurations[beachInteraction]) {beachInteraction=-1;beachInteractionTime=0;interactionClosing=false;}
    }
    return nearbyBeachObject;
}

glm::mat4 Game::drawBeachInteractions(float heldBlend,float heldAim,glm::vec3 heldRadioPosition,glm::vec3 heldFlarePosition) {
    float time=beachInteractionTime;
    float crateOpen=0,suitcaseOpen=0,radioExtension=0,radioTurn=0;
    if(beachInteraction==0) {crateOpen=std::clamp((time-.6f)/1.2f,0.0f,1.0f);if(time>6.3f) crateOpen=std::clamp((7.5f-time)/1.2f,0.0f,1.0f);}
    if(beachInteraction==2) {suitcaseOpen=std::clamp((time-.6f)/1.2f,0.0f,1.0f);if(time>8.5f) suitcaseOpen=std::clamp((9.4f-time)/.9f,0.0f,1.0f);}
    for(size_t part=0;part<beachCrate.meshes.size();part++) {
        beachCrate.partTransforms[part]=glm::mat4(1);
        if(lower(beachCrate.meshNames[part]).find("lid")!=std::string::npos) {
            glm::vec3 low(1e20f),high(-1e20f);
            for(const Vertex& vertex:beachCrate.meshes[part]->vertices) {glm::vec3 point=glm::vec3(beachCrate.model*glm::vec4(vertex.Position,1));low=glm::min(low,point);high=glm::max(high,point);}
            glm::vec3 hinge(0,low.y,low.z);
            glm::mat4 motion=glm::translate(glm::mat4(1),hinge)*glm::rotate(glm::mat4(1),-glm::radians(105.0f)*crateOpen,glm::vec3(1,0,0))*glm::translate(glm::mat4(1),-hinge);
            beachCrate.partTransforms[part]=glm::inverse(beachCrate.model)*motion*beachCrate.model;
        }
    }
    for(size_t part=0;part<beachSuitcase.meshes.size();part++) {
        beachSuitcase.partTransforms[part]=glm::mat4(1);
        if(beachSuitcase.meshNames[part].find("CaseLid")!=std::string::npos) {
            glm::vec3 hinge(0,1275,80);
            beachSuitcase.partTransforms[part]=glm::translate(glm::mat4(1),hinge)*glm::rotate(glm::mat4(1),-glm::radians(105.0f)*suitcaseOpen,glm::vec3(1,0,0))*glm::translate(glm::mat4(1),-hinge);
        }
    }
    if(beachInteraction==1) {
        radioExtension=std::clamp(time/1.2f,0.0f,1.0f);if(time>7) radioExtension=std::clamp((8.2f-time)/1.2f,0.0f,1.0f);
        radioTurn=std::clamp(time/.8f,0.0f,1.0f);if(time>7) radioTurn=std::clamp((7.8f-time)/.8f,0.0f,1.0f);
    }
    beachRadio.partTransforms[1]=glm::translate(glm::mat4(1),radioKnobPivot)*glm::rotate(glm::mat4(1),glm::radians(150.0f)*radioTurn,glm::vec3(0,1,0))*glm::translate(glm::mat4(1),-radioKnobPivot);
    beachRadio.partTransforms[2]=glm::translate(glm::mat4(1),radioAntennaBase)*glm::scale(glm::mat4(1),glm::vec3(1,.04f+.96f*radioExtension,1))*glm::translate(glm::mat4(1),-radioAntennaBase);

    for(size_t part=0;part<beachFlare.meshes.size();part++) {
        glm::mat4 motion=glm::rotate(glm::mat4(1),0.0f,glm::vec3(1,0,0));
        glm::mat4 triggerMotion(1);
        if(beachInteraction==3 && time>=.70f && time<1.15f && (part==2 || part==3)) {
            float pull=std::clamp((time-.70f)/.25f,0.0f,1.0f);
            if(time>.95f) pull=std::clamp((1.15f-time)/.20f,0.0f,1.0f);
            glm::vec3 pivot(0,6.5f,-6.95f);float degrees=12;
            if(part==2) {pivot={0,10.0f,.60f};degrees=-18;}
            triggerMotion=glm::translate(glm::mat4(1),pivot)*glm::rotate(glm::mat4(1),glm::radians(degrees)*pull,glm::vec3(1,0,0))*glm::translate(glm::mat4(1),-pivot);
        }
        beachFlare.partTransforms[part]=glm::inverse(beachFlare.model)*motion*beachFlare.model*triggerMotion;
    }
    if(beachAnimationCheck && beachInteraction>=0 && time>1.8f && time<3.0f) {
        bool moved=beachInteraction==3 && heldBlend>.5f;
        SceneAsset* animated=&beachCrate;
        if(beachInteraction==1) animated=&beachRadio;
        if(beachInteraction==2) animated=&beachSuitcase;
        if(beachInteraction==3) animated=&beachFlare;
        for(const glm::mat4& motion:animated->partTransforms)
            for(int column=0;column<4;column++) for(int row=0;row<4;row++) {
            float expected=0;if(column==row) expected=1;
            if(std::abs(motion[column][row]-expected)>.001f) moved=true;
        }
        beachMotionSeen[beachInteraction]=beachMotionSeen[beachInteraction] || moved;
    }
    placeBeach(beachCrate,{3,0,1},1.15f,glm::radians(15.0f));
    drawCrateContents(time);
    drawBox({7,.43f,2},{1.5f,.1f,.65f},{.28f,.20f,.12f},false);
    drawBox({6.45f,.20f,2},{.09f,.4f,.5f},{.22f,.16f,.10f},false);
    drawBox({7.55f,.20f,2},{.09f,.4f,.5f},{.22f,.16f,.10f},false);
    glm::vec3 radioFeet(6.6f,.49f,2),flareFeet(7.25f,.49f,2);
    glm::mat4 heldRadioPose(1),heldFlarePose(1);
    if(beachInteraction==1) {
        glm::vec3 restCenter=radioFeet+glm::vec3(0,beachRadio.size.y*(.28f/3.5f)*.5f,0);
        glm::vec3 center=glm::mix(restCenter,heldRadioPosition,heldBlend);
        heldRadioPose=glm::rotate(glm::translate(glm::mat4(1),center),yaw*heldBlend,glm::vec3(0,1,0));
        beachRadio.draw(shader,glm::scale(heldRadioPose,glm::vec3(.28f/3.5f)));
        if(heldBlend>.05f) {
            glm::mat4 wrist=glm::translate(heldRadioPose,glm::vec3(.107f,-.12f,-.035f));
            wrist=glm::rotate(wrist,glm::radians(-100.0f),glm::vec3(0,0,1));
            jack.drawHeldHand(shader,wrist);
        }
    } else placeBeach(beachRadio,radioFeet,.28f,0);
    if(beachInteraction==3) {
        glm::vec3 restCenter=flareFeet+glm::vec3(0,beachFlare.size.y*(.26f/3.5f)*.5f,0);
        glm::vec3 center=glm::mix(restCenter,heldFlarePosition,heldBlend);
        heldFlarePose=glm::rotate(glm::translate(glm::mat4(1),center),yaw*heldBlend,glm::vec3(0,1,0));
        heldFlarePose=glm::rotate(heldFlarePose,heldAim*heldBlend,glm::vec3(1,0,0));
        beachFlare.draw(shader,glm::scale(heldFlarePose,glm::vec3(.26f/3.5f)));
        if(heldBlend>.05f) {
            glm::mat4 wrist=glm::translate(heldFlarePose,glm::vec3(.048f,-.09f,.025f));
            wrist=glm::rotate(wrist,glm::radians(-90.0f),glm::vec3(0,0,1));
            jack.drawHeldHand(shader,wrist,true);
        }
    } else placeBeach(beachFlare,flareFeet,.26f,0);
    placeBeach(beachSuitcase,{10,0,2},.75f,glm::radians(20.0f));

    drawSuitcaseContents(time);
    return heldFlarePose;
}
void Game::drawFlareTrail(glm::mat4 heldFlarePose,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up) {
    float time=beachInteractionTime;
    if(beachInteraction==3 && time>=.95f && time<4.0f) {
        float age=time-.95f;
        glm::vec3 muzzle=glm::vec3(heldFlarePose*glm::scale(glm::mat4(1),glm::vec3(.26f/3.5f))*beachFlare.model*glm::vec4(0,11.39f,-29.03f,1));
        glm::vec3 direction=glm::normalize(glm::mat3(heldFlarePose)*glm::vec3(0,0,-1));
        glm::mat4 facing=glm::inverse(glm::lookAt(cameraPos,target,up));facing[3]=glm::vec4(0,0,0,1);
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(GL_FALSE);shader.setInt("flareEffect",true);
        for(int spark=0;spark<18;spark++) {
            float trailAge=age-spark*.025f;if(trailAge<0) continue;
            glm::vec3 point=muzzle+direction*trailAge*9.0f+glm::vec3(0,-trailAge*trailAge*.8f,0);
            smokeQuad.draw(shader,glm::scale(glm::translate(glm::mat4(1),point)*facing,glm::vec3(.07f*(1-spark/20.0f))));
        }
        shader.setInt("flareEffect",false);glDepthMask(GL_TRUE);glDisable(GL_BLEND);
    }
}
