#include "game.h"

glm::vec3 lookDirection(float yaw,float pitch) {
    return {std::cos(pitch)*std::sin(yaw),std::sin(pitch),-std::cos(pitch)*std::cos(yaw)};
}

bool cameraClearOfPlayer(glm::vec3 cameraPos,glm::vec3 playerPos) {
    const glm::vec2 offset(cameraPos.x-playerPos.x,cameraPos.z-playerPos.z);
    return glm::dot(offset,offset)>=1.0f;
}

void Game::beachCameraKeys() {
    bool viewKeyDown=glfwGetKey(window,GLFW_KEY_V)==GLFW_PRESS;
    if(viewKeyDown && !previousPerspectiveKey && beachInteraction<0) thirdPerson=!thirdPerson;
    previousPerspectiveKey=viewKeyDown;
    int cameraButton=-1;
    for(int button=0;button<4;button++) {
        bool down=glfwGetKey(window,GLFW_KEY_1+button)==GLFW_PRESS;
        if(down && !previousViewKeys[button]) cameraButton=button;
        previousViewKeys[button]=down;
    }
    int windowWidth,windowHeight;glfwGetWindowSize(window,&windowWidth,&windowHeight);
    double cursorX,cursorY;glfwGetCursorPos(window,&cursorX,&cursorY);
    float mouseX=float(cursorX)*1280/std::max(windowWidth,1),mouseY=800-float(cursorY)*800/std::max(windowHeight,1);
    bool click=glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT)==GLFW_PRESS;
    if(click && !previousCameraClick && mouseY>=14 && mouseY<=50)
        for(int button=0;button<4;button++)
        if(mouseX>=buttonLeft[button] && mouseX<=buttonLeft[button]+buttonWidth[button]) cameraButton=button;
    previousCameraClick=click;
    if(cameraButton>=0 && beachInteraction<0) {
        if(cameraButton==3 && cameraView==CameraView::Perspective) thirdPerson=!thirdPerson;
        cameraView=buttonViews[cameraButton];
    }
}

void Game::beachCamera(glm::vec3 forward,glm::vec3 right,glm::vec3 heldDirection,glm::vec3& cameraPos,glm::vec3& target,glm::vec3& up) {
    target=playerPos+lookDirection(yaw,pitch);
    cameraPos=playerPos;
    up=glm::vec3(0,1,0);
    if(thirdPerson && (
        beachInteraction<0 ||
        cameraView==CameraView::Perspective
    )) {
        cameraPos=
        playerPos-forward*3.3f+
        glm::vec3(0,.7f,0);

        target=playerPos+forward*3.0f;
    }

    if(beachInteraction<0 &&
        cameraView==CameraView::Top) {
        cameraPos={0,125,30};
        target={0,0,30};
        up={0,0,-1};
    }
    if(beachInteraction<0 &&
        cameraView==CameraView::Front) {
        cameraPos={0,8,-110};
        target={0,8,30};
        up={0,1,0};
    }
    if(beachInteraction<0 &&
        cameraView==CameraView::Side) {
        cameraPos={125,8,30};
        target={0,8,30};
        up={0,1,0};
    }

    if(beachInteraction>=0) {
        float blend=std::clamp(beachInteractionTime/.6f,0.0f,1.0f);
        float end=beachDurations[beachInteraction]-.6f;
        if(beachInteractionTime>end) blend=std::clamp((beachDurations[beachInteraction]-beachInteractionTime)/.6f,0.0f,1.0f);
        blend=blend*blend*(3-2*blend);
        glm::vec3 focusOffset(0,.45f,.65f);
        if(beachInteraction==0) focusOffset={.32f,.95f,1.05f};
        if(beachInteraction==2) focusOffset={.24f,.95f,.77f};
        glm::vec3 focusEye=beachInteractionTarget+focusOffset,focusTarget=beachInteractionTarget;
        if(beachInteraction==1) {focusEye=playerPos;focusTarget=playerPos+forward*.65f+right*.025f+glm::vec3(0,-.15f,0);}
        if(beachInteraction==3) {focusEye=playerPos;focusTarget=playerPos+heldDirection*4.0f-glm::vec3(0,.30f,0);}
        cameraPos=glm::mix(cameraPos,focusEye,blend);
        target=glm::mix(target,focusTarget,blend);
        up={0,1,0};
    }
    if(beachInteraction<0 && thirdPerson && cameraView==CameraView::Perspective) {
        glm::vec3 desired=cameraPos;
        for(int sample=1;sample<=32;sample++) {
            float amount=sample/32.0f;glm::vec3 point=glm::mix(playerPos,desired,amount);
            if(point.y<2.5f && !beachCanWalkTo(point)) {cameraPos=glm::mix(playerPos,desired,std::max(0.0f,amount-.08f));break;}
        }
    }
    if(horrorActive) {
        float cycleTime=std::fmod(float(horrorTime),40.0f);

        float danger=0.0f;

        if((cycleTime>=11.0f && cycleTime<22.0f) ||
            cycleTime>=29.0f) {
            float age=cycleTime-
            (cycleTime>=29.0f?29.0f:11.0f);

            danger=std::clamp(
                age/5.0f,0.0f,1.0f
            );

            danger*=1.0f-std::clamp(
                (age-8.0f)/3.0f,
                0.0f,1.0f
            );
        }

        bool overview=
        cameraView!=CameraView::Perspective &&
        beachInteraction<0;

        float amplitude=overview?
        (.20f+.70f*danger):
        (.018f+.095f*danger);

        glm::vec3 shake(
            std::sin(cycleTime*29.0f)*amplitude,
            std::sin(cycleTime*37.0f)*amplitude*.6f,
            std::sin(cycleTime*23.0f)*amplitude*.3f
        );

        cameraPos+=shake;
        target+=shake;
    }
}

