#include "game.h"

void Game::swanCameraKeys(float& mouseX,float& mouseY) {
    bool perspectiveKey=glfwGetKey(window,GLFW_KEY_V)==GLFW_PRESS;
    if(perspectiveKey && !previousPerspectiveKey && !computerTyping)
        thirdPerson=!thirdPerson;
    previousPerspectiveKey=perspectiveKey;
    int selectedCameraButton=-1;
    for(int button=0;button<4;button++) {
        bool down=glfwGetKey(window,GLFW_KEY_1+button)==GLFW_PRESS;
        if(down && !previousViewKeys[button]) selectedCameraButton=button;
        previousViewKeys[button]=down;
    }
    int windowWidth,windowHeight;
    glfwGetWindowSize(window,&windowWidth,&windowHeight);
    double cursorX,cursorY;
    glfwGetCursorPos(window,&cursorX,&cursorY);
    mouseX=0;mouseY=0;
    if(windowWidth>0 && windowHeight>0) {
        mouseX=float(cursorX)*1280/windowWidth;
        mouseY=800-float(cursorY)*800/windowHeight;
    }
    bool cameraClick=glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT)==GLFW_PRESS;
    if(cameraClick && !previousCameraClick && mouseY>=14 && mouseY<=50) {
        for(int button=0;button<4;button++)
            if(mouseX>=buttonLeft[button] && mouseX<=buttonLeft[button]+buttonWidth[button]) selectedCameraButton=button;
    }
    previousCameraClick=cameraClick;
    if(selectedCameraButton>=0 && !computerTyping && !computerActive && !cupboardInteracting && !recordInteracting && !bunkerInteracting) {
        if(selectedCameraButton==3 && cameraView==CameraView::Perspective) thirdPerson=!thirdPerson;
        cameraView=buttonViews[selectedCameraButton];
    }
}

void Game::swanCamera(float horrorMotionTime,float horrorMotion,glm::vec3& cameraPos,glm::vec3& renderTarget,glm::vec3& renderUp,bool& overviewActive) {
    cameraPos=playerPos;
    renderTarget=playerPos+lookDirection(yaw,pitch);
    if(thirdPerson && !computerActive && !cupboardInteracting && !recordInteracting && !bunkerInteracting) {
        glm::vec3 cameraGoal=playerPos-lookDirection(yaw,pitch)*2.0f+glm::vec3(0,.35f,0);
        cameraGoal.y=std::clamp(cameraGoal.y,.40f,3.15f);

        for(int step=1;step<=20;step++) {
            glm::vec3 next=glm::mix(playerPos,cameraGoal,step/20.0f);
            if(!canWalkTo(cameraPos,next,blastDoorProgress)) break;
            cameraPos=next;
        }
        renderTarget=playerPos+lookDirection(yaw,pitch)*2.0f;
    }
    if(computerActive) {
        float blend=std::clamp(float(interactionTime/.6),0.0f,1.0f);
        if(exitTime>=0 && interactionTime>=exitTime)
            blend=std::clamp(float((exitTime+.6-interactionTime)/.6),0.0f,1.0f);
        blend=blend*blend*(3-2*blend);
        cameraPos=glm::mix(savedPos,glm::vec3(-2.55f,1.48f,-.80f),blend);
        renderTarget=glm::mix(savedPos+lookDirection(savedYaw,savedPitch),computerTarget,blend);
    }
    if(cupboardInteracting) {
        float blend=std::clamp(float(cupboardTime/.6),0.0f,1.0f);
        if(cupboardTime>11.4) blend=std::clamp(float((12.0-cupboardTime)/.6),0.0f,1.0f);
        blend=blend*blend*(3-2*blend);
        cameraPos=glm::mix(savedPos,glm::vec3(-7.63f,1.64f,-.8f),blend);
        renderTarget=glm::mix(savedPos+lookDirection(savedYaw,savedPitch),cupboardTarget,blend);
    }
    if(recordInteracting) {
        float blend=std::clamp(float(recordTime/.6),0.0f,1.0f);
        if(recordTime>7.4) blend=std::clamp(float((8.0-recordTime)/.6),0.0f,1.0f);
        blend=blend*blend*(3-2*blend);
        cameraPos=glm::mix(savedPos,glm::vec3(-8.0f,1.40f,-.60f),blend);
        renderTarget=glm::mix(savedPos+lookDirection(savedYaw,savedPitch),recordTarget,blend);
    }
    if(bunkerInteracting) {
        float blend=std::clamp(float(bunkerTime/.6),0.0f,1.0f);
        if(bunkerTime>8.4) blend=std::clamp(float((9.0-bunkerTime)/.6),0.0f,1.0f);
        blend=blend*blend*(3-2*blend);
        cameraPos=glm::mix(savedPos,glm::vec3(.95f,1.65f,2.45f),blend);
        renderTarget=glm::mix(savedPos+lookDirection(savedYaw,savedPitch),bunkerTarget,blend);
    }

    if(bunkerInteracting) {
        bool movingDoor=
        (bunkerTime>2.4 && bunkerTime<3.6) ||
        (bunkerTime>5.3 && bunkerTime<6.5);

        if(movingDoor) {
            cameraPos.x+=
            std::sin(bunkerTime*38.0)*.009f;

            cameraPos.y+=
            std::sin(bunkerTime*45.0)*.006f;
        }
    }

    renderUp=glm::vec3(0,1,0);
    overviewActive=cameraView!=CameraView::Perspective && !computerActive && !cupboardInteracting && !recordInteracting && !bunkerInteracting;
    if(overviewActive) {
        if(cameraView==CameraView::Top) {
            cameraPos={-2.0f,18,1};renderTarget={-2.0f,0,1};renderUp={0,0,-1};
        } else if(cameraView==CameraView::Front) {
            cameraPos={-2.0f,1.7f,18};renderTarget={-2.0f,1.7f,1};
        } else if(cameraView==CameraView::Side) {
            cameraPos={20,1.7f,1};renderTarget={-2.5f,1.7f,1};
        }
    }
    if(horrorMotion>0) {
        glm::vec3 shake(
            std::sin(horrorMotionTime*31)*.035f,
            std::sin(horrorMotionTime*43)*.025f,
            std::sin(horrorMotionTime*29)*.012f);
        shake*=horrorMotion;
        cameraPos+=shake;
        renderTarget+=shake;
        renderTarget.x+=std::sin(horrorMotionTime*23)*.025f*horrorMotion;
        renderTarget.y+=std::sin(horrorMotionTime*37)*.020f*horrorMotion;
        renderUp.x=std::sin(horrorMotionTime*19)*.009f*horrorMotion;
    }
}
