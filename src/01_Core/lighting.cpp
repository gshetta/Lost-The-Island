#include "game.h"

bool warningActive(double timeLeft) {
    return timeLeft <= 5.0;
}
float countdownRedLight(double timeLeft,double failureTime) {
    if(timeLeft<=0 && failureTime>=1.45) return 1;
    return 0;
}

void Game::beachLightKeys() {
    for(int key=0;key<4;key++) {
        bool down=glfwGetKey(
            window,lightKeys[key]
        )==GLFW_PRESS;

        if(down && !previousLightKeys[key]) {
            if(key==0)
                beachFlashlightOn=!beachFlashlightOn;

            if(key==1)
                beachFlashLevel=(beachFlashLevel+1)%3;

            if(key==2)
                beachSunLevel=(beachSunLevel+1)%3;

            if(key==3)
                beachFireLevel=(beachFireLevel+1)%3;
        }

        previousLightKeys[key]=down;
    }
}

void Game::applyBeachLighting(double now,glm::vec3 cameraPos) {
    shader.setFloat("beachTime",float(now));
    shader.setFloat("beachWind",beachHorrorAmount);
    shader.setInt("clockDisplay",false);shader.setInt("blastPanel",false);shader.setInt("smokeEffect",false);
    shader.setInt("beachSky",true);glDepthMask(GL_FALSE);
    drawBox(cameraPos,{390,390,390},{1,1,1},false);
    glDepthMask(GL_TRUE);shader.setInt("beachSky",false);
    shader.setInt("animatedCharacter",false);shader.setInt("unlit",false);
    shader.setFloat("warningStrength",0);shader.setFloat("roomIntensity",1.0f);
    if(horrorActive) shader.setFloat("roomIntensity",.15f+.12f*float(std::abs(std::sin(horrorTime*7))));
    shader.setFloat(
        "flashlightStrength",
        beachFlashlightOn?
        flashlightLevels[beachFlashLevel]:0.0f
    );

    shader.setVec3(
        "campfirePosition",campfirePosition
    );

    shader.setFloat(
        "campfireStrength",
        beachFireLevels[beachFireLevel]
    );

    shader.setFloat(
        "beachSunStrength",
        beachSunLevels[beachSunLevel]
    );if(beachInteraction==1 || beachInteraction==3) shader.setFloat("flashlightStrength",0);if(beachInteraction==0 || beachInteraction==2) shader.setFloat("flashlightStrength",0.0f);
    shader.setVec3("flashlightPosition",playerPos);shader.setVec3("flashlightDirection",lookDirection(yaw,pitch));
    shader.setVec3("deskLightPosition",glm::vec3(0,-100,0));shader.setVec3("deskLightDirection",glm::vec3(0,-1,0));
}

void Game::swanLightKeys() {
    for(int key=0;key<4;key++) {
        bool down=glfwGetKey(window,lightKeys[key])==GLFW_PRESS;
        if(down && !previousLightKeys[key] && !computerTyping) {
            if(key==0) flashlightOn=!flashlightOn;
            if(key==1) flashlightLevel=(flashlightLevel+1)%3;
            if(key==2) roomLightLevel=(roomLightLevel+1)%3;
            if(key==3) alarmLightLevel=(alarmLightLevel+1)%3;
        }
        previousLightKeys[key]=down;
    }
}

float Game::applySwanLighting(bool swanBlackout,bool objectsFlying,float electromagneticPulse,glm::vec3 renderTarget) {
    shader.setInt("unlit",false);
    float roomWarning=countdownRedLight(timeLeft,clockFailureTime);
    if(horrorActive && horrorTime>=1.5) roomWarning=1;
    roomWarning=std::max(roomWarning,alarmLightLevels[alarmLightLevel]);
    float powerLoss=0;
    float mapGlow=0;

    if(horrorActive) {
        if(swanBlackout) {
            powerLoss=1.0f;

            mapGlow=.85f+
            .15f*std::sin(float(horrorTime)*2);

            roomWarning*=.025f;
        } else if(objectsFlying) {
            float flicker=.5f+
            .5f*std::sin(float(horrorTime)*2.4f);

            powerLoss=.12f+
            .40f*flicker*electromagneticPulse;

            roomWarning*=.65f+.35f*flicker;
        }
    }


    if(horrorActive && !swanBlackout) {
        float electricalTime=float(horrorTime);

        float instability=
        std::sin(electricalTime*2.7f)*.50f+
        std::sin(electricalTime*4.1f)*.30f+
        std::sin(electricalTime*1.3f)*.20f;

        bool powerInterrupted=
        instability>.22f;

        if(powerInterrupted) {
            powerLoss=std::max(
                powerLoss,.97f
            );
        } else {
            powerLoss=.06f;
        }

        roomWarning*=powerInterrupted?
        .55f:1.0f;
    }

    shader.setFloat("swanPowerLoss",powerLoss);
    shader.setFloat("swanMapGlow",mapGlow);
    shader.setFloat("swanSurge",electromagneticPulse);
    shader.setInt("swanGhost",false);

    shader.setFloat("warningStrength",roomWarning);
    shader.setFloat("roomIntensity",roomLightLevels[roomLightLevel]);
    glm::vec3 flashlightDirection=lookDirection(yaw,pitch);
    if(computerActive || cupboardInteracting || recordInteracting || bunkerInteracting)
        flashlightDirection=glm::normalize(renderTarget-playerPos);
    glm::vec3 flashlightRight(std::cos(yaw),0,std::sin(yaw));
    shader.setVec3("flashlightPosition",playerPos+flashlightRight*.16f+glm::vec3(0,-.14f,0)+flashlightDirection*.10f);
    shader.setVec3("flashlightDirection",flashlightDirection);
    float flashlightStrength=0;
    if(flashlightOn) flashlightStrength=flashlightLevels[flashlightLevel];
    shader.setFloat("flashlightStrength",bunkerInteracting?0.25f*flashlightStrength:flashlightStrength);
    shader.setVec3("alarmPosition",alarmPosition);
    shader.setVec3("deskLightPosition",glm::vec3(-3.20f,1.24f,-1.55f));
    shader.setVec3("deskLightDirection",glm::normalize(glm::vec3(.57f,-.69f,.55f)));

    return roomWarning;
}
