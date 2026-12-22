#include "game.h"

void Game::updateSwanInteractions(double elapsed,float deltaTime) {
    bool pressed=interactionRequested;
    interactionRequested=false;
    if(pressed && (computerActive || cupboardInteracting || recordInteracting || bunkerInteracting))
        interactionClosing=true;
    if(glfwGetKey(window,GLFW_KEY_ESCAPE)==GLFW_PRESS) glfwSetWindowShouldClose(window,true);
    if(!computerActive && !cupboardInteracting && !recordInteracting && !bunkerInteracting) {
        moveSwan(deltaTime);
        bool nearBunker=canInteract(playerPos,lookDirection(yaw,pitch),bunkerTarget,3.0f,50.0f);
        bool nearCupboard=canInteract(playerPos,lookDirection(yaw,pitch),cupboardTarget,2.5f,45.0f);
        bool nearComputer=canInteract(playerPos,lookDirection(yaw,pitch),computerTarget,2.2f,35.0f);
        bool nearRecord=canInteract(playerPos,lookDirection(yaw,pitch),recordTarget,2.4f,40.0f);
        bool nearProjector=canInteract(playerPos,lookDirection(yaw,pitch),projectorTarget,2.5f,45.0f);
        float projectorDistance=glm::distance(playerPos,projectorTarget);
        if(pressed) interactionClosing=false;
        if(pressed && nearProjector &&
            (!nearBunker || projectorDistance<glm::distance(playerPos,bunkerTarget)) &&
            (!nearCupboard || projectorDistance<glm::distance(playerPos,cupboardTarget)) &&
            (!nearComputer || projectorDistance<glm::distance(playerPos,computerTarget)) &&
            (!nearRecord || projectorDistance<glm::distance(playerPos,recordTarget))) {
            if(!horrorActive) projectorManual=!projectorManual;
        }
        else if(pressed && nearBunker &&
            (!nearComputer || glm::distance(playerPos,bunkerTarget)<glm::distance(playerPos,computerTarget)) &&
            (!nearCupboard || glm::distance(playerPos,bunkerTarget)<glm::distance(playerPos,cupboardTarget)) &&
            (!nearRecord || glm::distance(playerPos,bunkerTarget)<glm::distance(playerPos,recordTarget))) {
            bunkerInteracting=true;bunkerTime=0;
            savedPos=playerPos;savedYaw=yaw;savedPitch=pitch;
        }
        else if(pressed && nearCupboard &&
            (!nearComputer || glm::distance(playerPos,cupboardTarget)<glm::distance(playerPos,computerTarget)) &&
            (!nearRecord || glm::distance(playerPos,cupboardTarget)<glm::distance(playerPos,recordTarget))) {
            cupboardInteracting=true;cupboardTime=0;
            savedPos=playerPos;savedYaw=yaw;savedPitch=pitch;
        }
        else if(pressed && nearRecord &&
            (!nearComputer || glm::distance(playerPos,recordTarget)<glm::distance(playerPos,computerTarget))) {
            recordInteracting=true;recordTime=0;
            recordOpen=true;
            savedPos=playerPos;savedYaw=yaw;savedPitch=pitch;
        }
        else if(pressed && nearComputer) {
            computerActive=true;interactionTime=0;resetDone=false;
            computerTyping=true;submitNumbers=false;enteredNumbers.clear();
            exitTime=-1;invalidEntry=false;terminal=">: ";
            savedPos=playerPos;savedYaw=yaw;savedPitch=pitch;
        }
    } else if(computerActive) {
        interactionTime+=elapsed;

        if(!resetDone) {
            terminal=">: "+enteredNumbers;
            if(submitNumbers) {
                submitNumbers=false;
                if(correctNumbers(enteredNumbers)) {
                    timeLeft=108;
                    clockFailureTime=-1;
                    horrorActive=false;
                    horrorTime=0;
                    resetDone=true;
                    computerTyping=false;
                    terminal="EXECUTE: ACCEPTED";
                    exitTime=-1;
                } else {
                    invalidEntry=true;
                    enteredNumbers.clear();
                    terminal="INVALID - RETRY";
                }
            }
        }
        if(pressed && exitTime<0) {
            computerTyping=false;
            exitTime=interactionTime;
        }
        if(exitTime>=0 && interactionTime>=exitTime+.6) {
            computerActive=false;computerTyping=false;
            playerPos=savedPos;yaw=savedYaw;pitch=savedPitch;terminal=">:";
        }
    }
    if(bunkerInteracting) {
        bunkerTime+=elapsed;
        if(!interactionClosing) bunkerTime=std::min(bunkerTime,5.3);

        bunkerWheelTurn=std::clamp(
            float((bunkerTime-.6)/1.4),
            0.0f,1.0f
        );

        bunkerOpening=std::clamp(
            float((bunkerTime-2.4)/1.2),
            0.0f,1.0f
        );

        if(bunkerTime>5.3)
            bunkerOpening=std::clamp(
            float((6.5-bunkerTime)/1.2),
            0.0f,1.0f
        );

        if(bunkerTime>7.2)
            bunkerWheelTurn=std::clamp(
            float((8.4-bunkerTime)/1.2),
            0.0f,1.0f
        );

        if(bunkerTime>=9.0) {
            bunkerInteracting=false;
            bunkerOpening=0;
            bunkerWheelTurn=0;
            playerPos=savedPos;
            yaw=savedYaw;
            pitch=savedPitch;
        }
    }

    if(cupboardInteracting) {
        cupboardTime+=elapsed;
        if(!interactionClosing) cupboardTime=std::min(cupboardTime,8.0);
        float opening=std::clamp(float((cupboardTime-.6)/1.0),0.0f,1.0f);
        if(cupboardTime>10.4)
            opening=std::clamp(float((11.4-cupboardTime)/1.0),0.0f,1.0f);
        cupboardAngle=glm::radians(100.0f)*opening;
        if(cupboardTime>=12.0) {
            cupboardInteracting=false;cupboardAngle=0;
            playerPos=savedPos;yaw=savedYaw;pitch=savedPitch;
        }
    }

    if(recordInteracting) {
        recordTime+=elapsed;
        if(!interactionClosing) recordTime=std::min(recordTime,5.6);

        float lidOpening=std::clamp(
            float(recordTime-.6),0.0f,1.0f
        );

        float armMovement=std::clamp(
            float((recordTime-1.6)/.6),
            0.0f,1.0f
        );

        if(recordTime>5.6) {
            armMovement=1.0f-std::clamp(
                float((recordTime-5.6)/.6),
                0.0f,1.0f
            );
        }

        if(recordTime>6.2) {
            lidOpening=1.0f-std::clamp(
                float(recordTime-6.2),
                0.0f,1.0f
            );
        }

        lidAngle=-glm::radians(70.0f)*lidOpening;
        tonearmAngle=-glm::radians(24.0f)*armMovement;

        if(recordTime>=2.2 && recordTime<6.2) {
            recordAngle=std::fmod(
                recordAngle+float(elapsed)*3.5f,
                glm::radians(360.0f)
            );
        }

        if(recordTime>=8.0) {
            recordInteracting=false;
            recordOpen=false;
            recordAngle=0;
            lidAngle=0;
            tonearmAngle=0;

            playerPos=savedPos;
            yaw=savedYaw;
            pitch=savedPitch;
        }
    }
}

