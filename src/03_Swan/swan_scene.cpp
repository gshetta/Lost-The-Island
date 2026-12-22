#include "game.h"

void Game::swanFrame(double now,double elapsed,float deltaTime) {
    tickCountdown(elapsed);
    tickSwanHorror(elapsed);
    playerMoving=false;
    swanLightKeys();
    float mouseX,mouseY;
    swanCameraKeys(mouseX,mouseY);
    updateSwanInteractions(elapsed,deltaTime);
    auto [visibleCupboardAngle,visibleLidAngle,visibleTonearmAngle,visibleRecordAngle,
    swanBlackout,swanApparition,objectsFlying,electromagneticPulse,horrorMotionTime,horrorMotion]
    = updateSwanEffects(now,elapsed,deltaTime);
    updateClockFlip(float(elapsed));
    updateProjector(float(elapsed));
    if(playerMoving) jack.walkTime+=deltaTime*1.7f;
    else jack.walkTime=.6f;
    glm::vec3 cameraPos,renderTarget,renderUp;
    bool overviewActive;
    swanCamera(horrorMotionTime,horrorMotion,cameraPos,renderTarget,renderUp,overviewActive);
    int width,height;
    glfwGetFramebufferSize(window,&width,&height);
    if(width<=0 || height<=0) return;
    drawSwanDisplays();
    glViewport(0,0,width,height);
    glClearColor(.035f,.045f,.045f,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    shader.use();
    shader.setMat4("projection",glm::perspective(glm::radians(58.0f),float(width)/height,.05f,70.0f));
    // Orthographic views preserve object proportions; perspective uses a frustum.
    if(overviewActive) {
        float halfWidth=8.2f,halfHeight=2.8f;
        if(cameraView==CameraView::Top) halfHeight=5.6f;
        if(cameraView==CameraView::Side) { halfWidth=5.8f; halfHeight=2.8f; }
        float aspect=float(width)/height;
        halfHeight=std::max(halfHeight,halfWidth/aspect);
        halfWidth=halfHeight*aspect;
        shader.setMat4("projection",glm::ortho(-halfWidth,halfWidth,-halfHeight,halfHeight,.1f,50.0f));
    }
    shader.setMat4("view",glm::lookAt(cameraPos,renderTarget,renderUp));
    shader.setVec3("viewPos",cameraPos);
    float roomWarning=applySwanLighting(swanBlackout,objectsFlying,electromagneticPulse,renderTarget);
    drawSwanRoom(overviewActive,horrorMotionTime,horrorMotion,electromagneticPulse);
    drawBunkerDoor();
    drawSwanProjector(horrorMotionTime,horrorMotion);
    drawCupboard(visibleCupboardAngle);
    drawRecordPlayer(visibleLidAngle,visibleTonearmAngle,visibleRecordAngle);
    drawLivingQuarters();
    drawSwanClockAndProps(roomWarning);
    if((thirdPerson || overviewActive) && !computerActive && !cupboardInteracting && !recordInteracting && !bunkerInteracting && (overviewActive || cameraClearOfPlayer(cameraPos,playerPos)))
        jack.draw(shader,glm::vec3(playerPos.x,0,playerPos.z),playerFacing);
    drawProjectorFilm();
    drawProjectorBeam();
    drawSwanHorror(now,swanApparition,objectsFlying,electromagneticPulse,cameraPos,renderTarget,renderUp);
    drawSwanHUD(mouseX,mouseY);
    glfwSwapBuffers(window);
}

void Game::drawSwanClockAndProps(float roomWarning) {
    shader.setFloat("clockFailureTime",clockFlipProgress>0?clockFlipProgress:-1.0f);
    glActiveTexture(GL_TEXTURE6);
    glBindTexture(GL_TEXTURE_2D,symbolTexture);
    shader.setInt("clockDisplay",true);
    shader.setMat4("clockLocal",clock.model);
    glActiveTexture(GL_TEXTURE7);
    glBindTexture(GL_TEXTURE_2D,clockTexture);
    glActiveTexture(GL_TEXTURE0);
    clock.draw(shader,glm::scale(glm::translate(glm::mat4(1),{-2.55f,1.94f,-2.70f}),glm::vec3(.85f/clock.size.x)));
    shader.setInt("clockDisplay",false);


    drawBox(alarmPosition+glm::vec3(0,0,-.21f),{.46f,.48f,.10f},{.16f,.17f,.15f},false);
    drawBox(alarmPosition+glm::vec3(0,-.23f,-.07f),{.36f,.07f,.28f},{.18f,.18f,.16f},false);
    shader.setInt("hasTexture",false);
    shader.setMat4("model",glm::scale(
        glm::translate(glm::mat4(1),alarmPosition),glm::vec3(.17f,.21f,.14f)));
    shader.setInt("unlit",roomWarning>0);
    if(roomWarning>0) shader.setVec3("baseColor",glm::vec3(1.0f,.025f,.012f));
    else shader.setVec3("baseColor",glm::vec3(.18f,.018f,.01f));
    alarmBulb.Draw(shader);
    shader.setInt("unlit",false);
    drawBox(alarmPosition+glm::vec3(-.21f,0,.09f),{.025f,.44f,.025f},{.13f,.14f,.12f},false);
    drawBox(alarmPosition+glm::vec3(.21f,0,.09f),{.025f,.44f,.025f},{.13f,.14f,.12f},false);
    drawBox(alarmPosition+glm::vec3(0,.22f,.09f),{.44f,.025f,.025f},{.13f,.14f,.12f},false);
    float pressDepth=0;
    if(computerActive && interactionTime>=3.08 && interactionTime<3.35) pressDepth=.025f;
    drawBox({-2.12f,.795f-pressDepth,-1.5f},{.10f,.03f,.07f},{.35f,.55f,.38f},false);


    for(size_t index=0;index<looseObjects.size();index++) {
        const LooseObject& object=looseObjects[index];
        glm::mat4 pose=glm::translate(glm::mat4(1),object.position);
        pose=glm::rotate(pose,object.rotation.y,glm::vec3(0,1,0));
        pose=glm::rotate(pose,object.rotation.x,glm::vec3(0,1,0));
        pose=glm::rotate(pose,object.rotation.z,glm::vec3(0,1,0));
        if(index<18) loosePaper.draw(shader,glm::scale(pose,glm::vec3(.10f)));
        else looseBook.draw(shader,glm::scale(pose,glm::vec3(.14f)));
    }
    metalMug.draw(shader,glm::scale(glm::translate(glm::mat4(1),
        glm::vec3(-1.65f,.835f,-1.35f)),glm::vec3(.04f)));
}
