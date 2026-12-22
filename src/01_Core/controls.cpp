#include "controls.h"

bool horrorToggleRequested = false;
bool interactionRequested = false;
bool computerTyping = false;
bool submitNumbers = false;
std::string enteredNumbers;
void interactionKey(GLFWwindow* window,int key,int,int action,int) {
    if(action!=GLFW_PRESS && action!=GLFW_REPEAT) return;
    if(computerTyping) {
        if(key>=GLFW_KEY_0 && key<=GLFW_KEY_9 && enteredNumbers.size()<20)
            enteredNumbers+=char('0'+key-GLFW_KEY_0);
        else if(key>=GLFW_KEY_KP_0 && key<=GLFW_KEY_KP_9 && enteredNumbers.size()<20)
            enteredNumbers+=char('0'+key-GLFW_KEY_KP_0);
        else if(key==GLFW_KEY_SPACE && enteredNumbers.size()<20)
            enteredNumbers+=' ';
        else if(key==GLFW_KEY_BACKSPACE && !enteredNumbers.empty())
            enteredNumbers.pop_back();
        else if((key==GLFW_KEY_ENTER || key==GLFW_KEY_KP_ENTER) && action==GLFW_PRESS)
            submitNumbers=true;
    }
    if(action!=GLFW_PRESS) return;
    if(key==GLFW_KEY_H) horrorToggleRequested=true;
    if(key==GLFW_KEY_E) interactionRequested=true;
    if(key==GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window,true);
}

#include "game.h"
#include "game_audio.h"

void Game::switchScene() {
    bool sceneKey=glfwGetKey(window,GLFW_KEY_TAB)==GLFW_PRESS;
    if(sceneKey && !previousSceneKey) {

        if(!beachScene &&
            (computerActive ||
            cupboardInteracting ||
            recordInteracting ||
            bunkerInteracting)) {
            playerPos=savedPos;
            yaw=savedYaw;
            pitch=savedPitch;
        }

        computerActive=false;
        computerTyping=false;
        submitNumbers=false;
        enteredNumbers.clear();

        resetDone=false;
        invalidEntry=false;
        interactionTime=0;
        exitTime=-1;
        terminal=">:";

        cupboardInteracting=false;
        cupboardTime=0;
        cupboardAngle=0;

        bunkerInteracting=false;
        bunkerTime=0;
        bunkerOpening=0;
        bunkerWheelTurn=0;

        recordInteracting=false;
        recordOpen=false;
        recordTime=0;
        recordAngle=0;
        lidAngle=0;
        tonearmAngle=0;

        interactionClosing=false;
        projectorManual=false;
        projectorPlaying=false;
        projectorWasHorror=false;
        projectorAudioStarted=false;
        gameAudio->stop(GameAudio::OrientationFilm);
        gameAudio->stop(GameAudio::ClockFlip);
        beachInteraction=-1;
        beachInteractionTime=0;

        interactionRequested=false;
        if(beachScene) {beachPos=playerPos;beachYaw=yaw;beachPitch=pitch;playerPos=swanPos;yaw=swanYaw;pitch=swanPitch;}
        else {swanPos=playerPos;swanYaw=yaw;swanPitch=pitch;playerPos=beachPos;yaw=beachYaw;pitch=beachPitch;}
        beachScene=!beachScene;
        cameraView=CameraView::Perspective;
        horrorToggleRequested=false;
    }
    previousSceneKey=sceneKey;
}

void Game::moveBeach(float deltaTime,glm::vec3& forward,glm::vec3& right) {
    if(glfwGetKey(window,GLFW_KEY_ESCAPE)==GLFW_PRESS) glfwSetWindowShouldClose(window,true);


    if(beachInteraction<0) {
        turnPlayer(deltaTime);
    }
    pitch=std::clamp(pitch,-1.2f,1.2f);
    forward=glm::vec3(std::sin(yaw),0,-std::cos(yaw));
    right=glm::vec3(std::cos(yaw),0,std::sin(yaw));
    glm::vec3 step(0);
    if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS) step+=forward;
    if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS) step-=forward;
    if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS) step-=right;
    if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS) step+=right;
    playerMoving=false;
    if(beachInteraction>=0) step=glm::vec3(0);
    if(glm::length(step)>.001f) {
        step=glm::normalize(step);glm::vec3 candidate=playerPos+step*deltaTime*2.2f;
        candidate.x=std::clamp(candidate.x,-22.0f,22.0f);
        candidate.z=std::clamp(candidate.z,-15.5f,76.0f);
        glm::vec3 previousPosition=playerPos;
        glm::vec3 horizontal(candidate.x,playerPos.y,playerPos.z);
        if(beachCanWalkTo(horizontal)) playerPos=horizontal;
        glm::vec3 forwardStep(playerPos.x,playerPos.y,candidate.z);
        if(beachCanWalkTo(forwardStep)) playerPos=forwardStep;
        playerMoving=glm::distance(previousPosition,playerPos)>.001f;
        if(playerMoving) playerFacing=std::atan2(step.x,step.z);
    }
    if(playerMoving) jack.walkTime+=deltaTime;
}

void Game::moveSwan(float deltaTime) {


    turnPlayer(deltaTime);
    pitch=std::clamp(pitch,-1.2f,1.2f);
    glm::vec3 forward(std::sin(yaw),0,-std::cos(yaw));
    glm::vec3 right(std::cos(yaw),0,std::sin(yaw));
    glm::vec3 movement(0);
    if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS) movement+=forward;
    if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS) movement-=forward;
    if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS) movement-=right;
    if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS) movement+=right;
    if(glm::length(movement)>0) {
        glm::vec3 previousPosition=playerPos;
        glm::vec3 candidate=playerPos+glm::normalize(movement)*deltaTime*2.2f;
        glm::vec3 horizontal( candidate.x,playerPos.y,playerPos.z );
        if(canWalkTo(playerPos,horizontal,blastDoorProgress)) playerPos=horizontal;
        glm::vec3 forwardStep(playerPos.x,playerPos.y,candidate.z);
        if(canWalkTo(playerPos,forwardStep,blastDoorProgress)) playerPos=forwardStep;
        playerMoving=glm::distance(previousPosition,playerPos)>.0001f;
        if(playerMoving) {
            glm::vec3 direction=glm::normalize(playerPos-previousPosition);
            playerFacing=std::atan2(direction.x,direction.z);
        }
    }
}

void Game::turnPlayer(float deltaTime) {
    bool turningLeft=
    glfwGetKey(window,GLFW_KEY_LEFT)==GLFW_PRESS;

    bool turningRight=
    glfwGetKey(window,GLFW_KEY_RIGHT)==GLFW_PRESS;

    if(turningLeft) yaw-=deltaTime*1.2f;
    if(turningRight) yaw+=deltaTime*1.2f;

    if(glfwGetKey(window,GLFW_KEY_UP)==GLFW_PRESS)
        pitch+=deltaTime;

    if(glfwGetKey(window,GLFW_KEY_DOWN)==GLFW_PRESS)
        pitch-=deltaTime;

    if(turningLeft || turningRight) {
        playerFacing=std::atan2(
            std::sin(yaw),
            -std::cos(yaw)
        );
    }
}
