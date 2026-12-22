#include "game.h"

void Game::drawSwanRoom(bool overviewActive,float horrorMotionTime,float horrorMotion,float electromagneticPulse) {

    drawBox({.5f,-.12f,1},{9,.24f,8},{1,1,1},true);
    drawBox({-6.5f,-.12f,.5f},{5,.24f,6},{1,1,1},true);
    drawBox({.5f,1.7f,-3},{9,3.4f,.2f},{.80f,.83f,.77f},true);
    if(!overviewActive || cameraView!=CameraView::Front) {
        drawBox({-1.625f,1.7f,5},{4.75f,3.4f,.2f},{.80f,.83f,.77f},true);
        drawBox({3.525f,1.7f,5},{2.95f,3.4f,.2f},{.80f,.83f,.77f},true);
        drawBox({1.4f,2.8f,5},{1.3f,1.2f,.2f},{.80f,.83f,.77f},true);
        drawBox({.75f,1.1f,5.45f},{.12f,2.2f,.9f},{.22f,.24f,.22f},true);
        drawBox({2.05f,1.1f,5.45f},{.12f,2.2f,.9f},{.22f,.24f,.22f},true);
        drawBox({1.4f,2.2f,5.45f},{1.3f,.1f,.9f},{.22f,.24f,.22f},true);
        drawBox({1.4f,0,5.45f},{1.3f,.1f,.9f},{.22f,.24f,.22f},true);
        shader.setInt("unlit",true);
        drawBox({1.4f,1.1f,5.9f},{1.3f,2.2f,.1f},{.008f,.010f,.009f},false);
        shader.setInt("unlit",false);
    }
    if(!overviewActive || cameraView!=CameraView::Side) drawBox({5,1.7f,1},{.2f,3.4f,8},{.80f,.83f,.77f},true);
    drawBox({-6.5f,1.7f,-2.5f},{5,3.4f,.2f},{.86f,.78f,.62f},true);
    if(!overviewActive || cameraView!=CameraView::Front) drawBox({-6.5f,1.7f,3.5f},{5,3.4f,.2f},{.86f,.78f,.62f},true);
    drawBox({-9,1.7f,.5f},{.2f,3.4f,6},{.86f,.78f,.62f},true);
    if(!overviewActive) drawBox({.5f,3.5f,1},{9,.2f,8},{.45f,.46f,.42f},true);
    if(!overviewActive) drawBox({-6.5f,3.5f,.5f},{5,.2f,6},{.45f,.46f,.42f},true);
    if(!overviewActive || cameraView!=CameraView::Side) {
        drawBox({-4,1.7f,-2.1f},{.35f,3.4f,1.8f},{.62f,.63f,.58f},true);
        drawBox({-4,1.7f,4},{.35f,3.4f,2},{.62f,.63f,.58f},true);
        drawBox({-4,2.9f,.9f},{.40f,1.0f,4.2f},{.30f,.32f,.29f},false);
        drawBox({-4,1.2f,-1.2f},{.48f,2.4f,.12f},{.23f,.25f,.23f},false);
        drawBox({-4,1.2f,3},{.48f,2.4f,.12f},{.23f,.25f,.23f},false);
    }
    for(int panel=0;panel<7;panel++) {
        float panelZ=-2.05f+panel*.85f;
        drawBox({-8.87f,1.1f,panelZ},{.08f,2.2f,.85f},{.28f,.20f,.12f},false);
    }

    if(!overviewActive || cameraView!=CameraView::Top) {
        for(int beam=0;beam<3;beam++)
            drawBox({-8.2f+beam*1.6f,3.26f,.5f},{.12f,.18f,6},{.24f,.21f,.16f},false);
        drawBox({0,3.25f,0},{2.1f,.08f,.32f},{.78f,.83f,.74f},false);
        drawBox({2.8f,3.25f,3},{2.1f,.08f,.32f},{.78f,.83f,.74f},false);
        drawBox({-6.5f,3.25f,0},{2.1f,.08f,.32f},{.88f,.80f,.62f},false);
    }
    shader.setInt("blastPanel",true);
    shader.setMat4("wallLocal",blastWall.model);
    shader.setFloat("mapReveal",1.0f);
    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_2D,mapTexture);
    glActiveTexture(GL_TEXTURE0);
    float doorHeight=1.20f+4.0f*(1.0f-blastDoorProgress);
    glm::mat4 wallPlacement=glm::translate(glm::mat4(1),{-4.0f,doorHeight,.9f});
    wallPlacement=glm::rotate(wallPlacement,glm::radians(90.0f),glm::vec3(0,1,0));
    wallPlacement=glm::rotate(wallPlacement,glm::radians(90.0f),glm::vec3(1,0,0));
    wallPlacement=glm::scale(wallPlacement,glm::vec3(4.2f/3.5f,1,2.4f/3.5f));
    if(overviewActive) glEnable(GL_CLIP_DISTANCE0);
    if(!overviewActive || cameraView!=CameraView::Side) blastWall.draw(shader,wallPlacement);
    glDisable(GL_CLIP_DISTANCE0);
    shader.setInt("blastPanel",false);
    drawBox({-2.55f,.72f,-1.7f},{2.4f,.12f,1.25f},{.34f,.29f,.20f},false);
    drawBox({-3.5f,.35f,-1.7f},{.12f,.70f,1},{.2f,.22f,.21f},false);
    drawBox({-1.6f,.35f,-1.7f},{.12f,.70f,1},{.2f,.22f,.21f},false);
    shader.setVec3("baseColor",{.55f,.55f,.55f});
    computer.draw(shader,glm::scale(glm::translate(glm::mat4(1),computerPosition),glm::vec3(computerScale)));
    float lampScale=.55f/deskLamp.size.y;
    glm::mat4 lampPlacement=glm::translate(glm::mat4(1),
        {-3.35f,.78f+deskLamp.size.y*lampScale*.5f,-1.55f});
    lampPlacement=glm::rotate(lampPlacement,glm::radians(180.0f),glm::vec3(0,1,0));
    if(horrorActive) {
        lampPlacement=glm::rotate(
            lampPlacement,
            std::sin(float(horrorTime)*3.1f)*
            glm::radians(5.0f)*electromagneticPulse,
            glm::vec3(0,0,1)
        );

        lampPlacement=glm::rotate(
            lampPlacement,
            std::sin(float(horrorTime)*2.3f)*
            glm::radians(3.0f)*electromagneticPulse,
            glm::vec3(1,0,0)
        );
    }

    lampPlacement=glm::scale(
        lampPlacement,glm::vec3(lampScale)
    );
    deskLamp.draw(shader,lampPlacement);
    float chairScale=1.10f/officeChair.size.y;
    float chairShiftX=std::sin(horrorMotionTime*1.7f)*.10f*horrorMotion;
    float chairShiftZ=std::sin(horrorMotionTime*1.1f)*.10f*horrorMotion;
    float chairTurn=std::sin(horrorMotionTime*1.4f)*glm::radians(8.0f)*horrorMotion;
    glm::mat4 chairPlacement=glm::translate(glm::mat4(1),
        {-2.28f+chairShiftX,officeChair.size.y*chairScale*.5f,-.10f+chairShiftZ});
    chairPlacement=glm::rotate(chairPlacement,glm::radians(165.0f)+chairTurn,glm::vec3(0,1,0));
    chairPlacement=glm::scale(chairPlacement,glm::vec3(chairScale));
    officeChair.draw(shader,chairPlacement);
    float shelfScale=2.15f/bookshelf.size.y;
    glm::mat4 shelfPlacement=glm::translate(glm::mat4(1),
        {-1.75f,bookshelf.size.y*shelfScale*.5f,4.55f});
    shelfPlacement=glm::rotate(shelfPlacement,glm::radians(180.0f),glm::vec3(0,1,0));
    shelfPlacement=glm::scale(shelfPlacement,glm::vec3(shelfScale));
    bookshelf.draw(shader,shelfPlacement);
    for(int panel=0;panel<3;panel++) {
        glm::vec3 position(4.35f,0,-.10f+panel*1.70f);
        float rotation=-glm::radians(90.0f);
        float panelScale=std::min(1.15f/controlPanels[panel].size.y,
            1.20f/controlPanels[panel].size.x);
        position.y=.50f+controlPanels[panel].size.y*panelScale*.5f;
        drawBox({position.x,.25f,position.z},{.70f,.50f,1.20f},{.19f,.22f,.20f},false);
        glm::mat4 placement=glm::translate(glm::mat4(1),position);
        placement=glm::rotate(placement,rotation,glm::vec3(0,1,0));
        placement=glm::scale(placement,glm::vec3(panelScale));
        controlPanels[panel].draw(shader,placement);
    }
    shader.setInt("hasTexture",false);
    shader.setVec3("baseColor",glm::vec3(.06f,.065f,.055f));
    shader.setMat4("model",glm::scale(glm::translate(glm::mat4(1),{-.55f,2.35f,-2.895f}),
        glm::vec3(1.96f)));
    swanEmblem.Draw(shader);
    shader.setInt("hasTexture",true);
    shader.setVec3("baseColor",glm::vec3(.90f,.88f,.80f));
    shader.setMat4("model",glm::scale(glm::translate(glm::mat4(1),{-.55f,2.35f,-2.88f}),
        glm::vec3(1.90f)));
    swanEmblem.Draw(shader);
}

void Game::drawSwanProjector(float horrorMotionTime,float horrorMotion) {
    float pipeScale=3.10f/pipeAssembly.size.y;

    glm::vec3 pipePosition(3.4f,pipeAssembly.size.y*pipeScale*.5f,4.65f);
    glm::mat4 pipesPlacement=glm::translate(glm::mat4(1),pipePosition);
    pipesPlacement=glm::rotate(pipesPlacement,glm::radians(180.0f),glm::vec3(0,1,0));
    pipesPlacement=glm::scale(pipesPlacement,glm::vec3(pipeScale));
    pipeAssembly.draw(shader,pipesPlacement);

    drawBox({2.65f,2.25f,-2.855f},{3.0f,1.70f,.035f},{.68f,.66f,.59f},false);
    drawBox({2.65f,3.14f,-2.82f},{3.16f,.065f,.08f},{.12f,.13f,.12f},false);
    drawBox({2.65f,1.36f,-2.82f},{3.16f,.065f,.08f},{.12f,.13f,.12f},false);
    drawBox({1.10f,2.25f,-2.82f},{.055f,1.85f,.08f},{.12f,.13f,.12f},false);
    drawBox({4.20f,2.25f,-2.82f},{.055f,1.85f,.08f},{.12f,.13f,.12f},false);
    drawBox({2.45f,.72f,-1.0f},{1.65f,.12f,1.2f},{.32f,.26f,.18f},false);
    drawBox({1.80f,.35f,-1.0f},{.10f,.70f,1.0f},{.18f,.19f,.17f},false);
    drawBox({3.10f,.35f,-1.0f},{.10f,.70f,1.0f},{.18f,.19f,.17f},false);
    float projectorScale=.50f/filmProjector.size.y;
    glm::vec3 projectorShake(
        std::sin(horrorMotionTime*27)*.012f,
        std::abs(std::sin(horrorMotionTime*19))*.006f,
        std::sin(horrorMotionTime*23)*.010f);
    projectorShake*=horrorMotion;
    glm::vec3 projectorPosition(2.45f,.78f+filmProjector.size.y*projectorScale*.5f,-1.0f);
    glm::mat4 projectorPlacement=glm::translate(glm::mat4(1),projectorPosition+projectorShake);
    projectorPlacement=glm::rotate(projectorPlacement,-glm::radians(90.0f),glm::vec3(0,1,0));
    projectorPlacement=glm::scale(projectorPlacement,glm::vec3(projectorScale));
    filmProjector.draw(shader,projectorPlacement);
}

