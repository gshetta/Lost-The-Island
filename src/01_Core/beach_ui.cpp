#include "game.h"

void Game::drawRadioDisplay() {
    bool radioPowered=beachInteraction==1 && beachInteractionTime>=1.2f && beachInteractionTime<6.8f;
    glBindFramebuffer(GL_FRAMEBUFFER,beachRadioFBO);glViewport(0,0,512,352);glDisable(GL_DEPTH_TEST);
    glClearColor(.14f,.16f,.10f,1);if(radioPowered) glClearColor(.40f,.44f,.18f,1);glClear(GL_COLOR_BUFFER_BIT);
    shader.use();shader.setMat4("projection",glm::ortho(0.0f,512.0f,0.0f,352.0f,-1.0f,1.0f));shader.setMat4("view",glm::mat4(1));
    if(radioPowered) {
        drawLabel(shader,"EMERGENCY",textAt(22,327,0,2.5f),{.04f,.07f,.02f});
        drawLabel(shader,"[===]",textAt(405,327,0,2.5f),{.04f,.07f,.02f});
        if(beachInteractionTime<3.6f) drawLabel(shader,"SCANNING...",textAt(26,215,0,4.5f),{.04f,.07f,.02f});
        else {drawLabel(shader,"CH 16",textAt(26,230,0,9),{.04f,.07f,.02f});drawLabel(shader,"SIGNAL FOUND",textAt(26,80,0,3),{.04f,.24f,.06f});}
    }
    glEnable(GL_DEPTH_TEST);
}

void Game::drawBeachHUD(int nearbyBeachObject) {
    shader.setInt("beachAtmosphere",false);
    glDisable(GL_DEPTH_TEST);shader.setMat4("projection",glm::ortho(0.0f,1280.0f,0.0f,800.0f,-1.0f,1.0f));shader.setMat4("view",glm::mat4(1));
    drawLabel(shader,"OCEANIC 815 - SURVIVORS CAMP",textAt(25,765,0,2),{.95f,.96f,.85f});
    drawLabel(shader,"WASD MOVE | ARROWS LOOK | V CAMERA | H HORROR | TAB THE SWAN",textAt(25,75,0,1.7f),{.95f,.96f,.85f});
    std::string beachHint="Approach an object and face it | E interact | H horror";
    if(nearbyBeachObject>=0) beachHint="E - "+std::string(beachNames[nearbyBeachObject]);
    if(beachInteraction==0 || beachInteraction==3)
        beachHint=std::string(beachNames[beachInteraction])+" | AUTO RESET";
    else if(beachInteraction>=0)
        beachHint=interactionClosing?"Closing interaction...":
            std::string(beachNames[beachInteraction])+" | E - FINISH";
    drawLabel(shader,beachHint,textAt(25,110,0,1.7f),{.9f,.94f,.82f});

    std::string beachLightStatus=
    std::string("F FLASHLIGHT ")+
    (beachFlashlightOn?"ON":"OFF");

    beachLightStatus+=" | G BEAM "+
    std::to_string(beachFlashLevel+1);

    beachLightStatus+=" | L SUN "+
    std::to_string(beachSunLevel+1);

    beachLightStatus+=" | P FIRE "+
    std::to_string(beachFireLevel);

    drawLabel(
        shader,
        beachLightStatus,
        textAt(25,735,0,1.7f),
        {.95f,.95f,.85f}
    );
    for(int button=0;button<4;button++) {
        shader.setInt("unlit",true);
        drawBox({buttonLeft[button]+buttonWidth[button]*.5f,32,0},{buttonWidth[button],36,.1f},{.12f,.20f,.18f},false);
        drawLabel(shader,buttonLabels[button],textAt(buttonLeft[button]+10,39,0,1.6f),{.9f,.96f,.85f});
    }
}

