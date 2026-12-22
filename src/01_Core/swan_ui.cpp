#include "game.h"

void Game::drawSwanDisplays() {

    glBindFramebuffer(GL_FRAMEBUFFER,terminalFBO);
    glViewport(0,0,1024,1024);
    glDisable(GL_DEPTH_TEST);
    glClearColor(.002f,.012f,.005f,1);
    glClear(GL_COLOR_BUFFER_BIT);
    shader.use();
    shader.setMat4("projection",glm::ortho(0.0f,1024.0f,0.0f,1024.0f,-1.0f,1.0f));
    shader.setMat4("view",glm::mat4(1));
    glm::mat4 terminalTransform=glm::scale(
        glm::translate(glm::mat4(1),{100,160,0}),glm::vec3(8,-8,1));
    if(horrorActive && !computerActive && !computerTyping) {
        const char* anomalyMessages[]={
            "SYSTEM UNSTABLE",
            "MAGNETIC FLUX",
            "CONTAINMENT FAILURE",
            "DO NOT LEAVE",
            "4 8 15 16 23 42",
            "SIGNAL INTERRUPTED"
        };

        int messageIndex=int(horrorTime/2.0)%6;

        drawLabel(
            shader,
            anomalyMessages[messageIndex],
            terminalTransform,
            {.18f,.90f,.26f}
        );

        for(int line=0;line<4;line++) {
            glm::mat4 glitchTransform=glm::scale(
                glm::translate(
                glm::mat4(1),
                glm::vec3(
                100.0f+
                std::sin(float(horrorTime)*8+line)*12,
                240.0f+line*105.0f,
                0
            )
            ),
                glm::vec3(5,-5,1)
            );

            drawLabel(
                shader,
                anomalyMessages[(messageIndex+line+1)%6],
                glitchTransform,
                {.05f,.42f,.12f}
            );
        }
    } else {
        drawLabel(
            shader,terminal,terminalTransform,
            {.20f,.95f,.30f}
        );
    }
    glBindFramebuffer(GL_FRAMEBUFFER,clockFBO);
    glViewport(0,0,1000,256);
    glClearColor(.012f,.012f,.012f,1);
    glClear(GL_COLOR_BUFFER_BIT);
    shader.setMat4("projection",glm::ortho(0.0f,1000.0f,0.0f,256.0f,-1.0f,1.0f));
    std::string digits=clockText(timeLeft);
    digits.erase(3,1);
    for(int digit=0;digit<5;digit++) {
        glEnable(GL_SCISSOR_TEST);
        glScissor(digit*200,0,200,256);
        if(digit>=3) glClearColor(.82f,.80f,.72f,1);
        else glClearColor(.012f,.012f,.012f,1);
        glClear(GL_COLOR_BUFFER_BIT);
        glm::vec3 ink(.90f,.88f,.78f);
        if(digit>=3) ink=glm::vec3(.035f);
        drawLabel(shader,digits.substr(digit,1),textAt(digit*200+45,230,0,22),ink);
        glDisable(GL_SCISSOR_TEST);
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    glEnable(GL_DEPTH_TEST);
}

void Game::drawSwanHUD(float mouseX,float mouseY) {

    glDisable(GL_DEPTH_TEST);
    shader.setMat4("projection",glm::ortho(0.0f,1280.0f,0.0f,800.0f,-1.0f,1.0f));
    shader.setMat4("view",glm::mat4(1));
    drawLabel(shader,"THE SWAN - COMPUTER ROOM / LIVING QUARTERS",textAt(25,765,0,2.0f),{.8f,.9f,.83f});
    drawLabel(shader,"WASD MOVE | ARROWS LOOK | E INTERACT | V CAMERA | H HORROR | TAB BEACH | ESC EXIT",textAt(25,60,0,1.8f),{.8f,.85f,.8f});
    std::string hint="Approach the computer and face its screen";
    if(canInteract(playerPos,lookDirection(yaw,pitch),computerTarget,2.2f,35.0f)) hint="Press E to enter the numbers";
    if(warningActive(timeLeft)) hint="WARNING - ENTER THE NUMBERS";
    if(!computerActive && canInteract(playerPos,lookDirection(yaw,pitch),cupboardTarget,2.5f,45.0f))
        hint="E - OPEN MEDICAL CUPBOARD";
    if(!computerActive && canInteract(playerPos,lookDirection(yaw,pitch),recordTarget,2.4f,40.0f)) {
        if(recordOpen) hint="E - STOP RECORD AND CLOSE LID";
        else hint="E - OPEN RECORD PLAYER AND START";
    }
    if(!computerActive && canInteract(playerPos,lookDirection(yaw,pitch),bunkerTarget,3.0f,50.0f)) hint="E - INSPECT BUNKER DOOR";
    if(!computerActive && canInteract(playerPos,lookDirection(yaw,pitch),projectorTarget,2.5f,45.0f))
        hint=horrorActive?"ORIENTATION FILM - HORROR PLAYBACK":
            (projectorManual?"E - STOP ORIENTATION FILM":"E - PLAY ORIENTATION FILM");
    if(bunkerInteracting) hint=interactionClosing?"Securing bunker door...":"Bunker door | E - FINISH";
    if(cupboardInteracting) hint=interactionClosing?"Closing cupboard...":"Medical cupboard | E - FINISH";
    if(recordInteracting) {
        if(recordOpen) hint=interactionClosing?"Stopping record...":"Record player | E - FINISH";
        else hint="Stopping record and closing lid";
    }
    if(computerActive) hint="Type 4 8 15 16 23 42 | ENTER submit | BACKSPACE edit | E leave";
    if(invalidEntry && computerActive && !resetDone) hint="Incorrect sequence - retry: 4 8 15 16 23 42 | ENTER submit";
    if(resetDone && computerActive) hint="Accepted - countdown reset to 108:00 | E - LEAVE";
    if(timeLeft<=0 && hint=="WARNING - ENTER THE NUMBERS")
        hint="SYSTEM FAILURE - use the computer to reset";
    drawLabel(shader,hint,textAt(25,105,0,2.2f),{.65f,.95f,.65f});
    std::string lightStatus="F FLASHLIGHT OFF";
    if(flashlightOn) lightStatus="F FLASHLIGHT ON";
    lightStatus+=" | G BEAM "+std::to_string(flashlightLevel+1);
    lightStatus+=" | L ROOM "+std::to_string(roomLightLevel+1);
    lightStatus+=" | P ALARM "+std::to_string(alarmLightLevel);
    drawLabel(shader,lightStatus,textAt(25,735,0,2.0f),{.73f,.80f,.72f});
    drawLabel(shader,"+",textAt(636,408,0,1.3f),{.9f,.9f,.9f});
    for(int button=0;button<4;button++) {
        bool selected=cameraView==buttonViews[button];
        bool hovered=mouseX>=buttonLeft[button] && mouseX<=buttonLeft[button]+buttonWidth[button] && mouseY>=14 && mouseY<=50;
        glm::vec3 border(.30f,.36f,.33f);
        if(hovered) border={.65f,.73f,.65f};
        if(selected) border={.50f,.85f,.59f};
        shader.setInt("unlit",true);
        drawBox({buttonLeft[button]+buttonWidth[button]*.5f,32,0},{buttonWidth[button],36,.1f},border,false);
        drawBox({buttonLeft[button]+buttonWidth[button]*.5f,32,0},{buttonWidth[button]-4,32,.1f},{.055f,.075f,.065f},false);
        drawLabel(shader,buttonLabels[button],textAt(buttonLeft[button]+10,39,0,1.6f),{.85f,.92f,.85f});
    }
    shader.setInt("unlit",false);
    glEnable(GL_DEPTH_TEST);
}
