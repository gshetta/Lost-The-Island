#include "game.h"

void Game::drawMainMenuPage(float mouseX,float mouseY,bool clicked,bool activate,bool upPressed,bool downPressed,int& selectedMenu,int& menuPage,bool& menuRunning) {
    glm::vec3 ivory(.86f,.90f,.83f),muted(.55f,.65f,.55f),dark(.045f,.075f,.052f);

            menuText(
                "L O S T",
                365,670,13.0f,
                ivory
            );

            menuText(
                "T H E   I S L A N D",
                496,535,2.8f,
                muted
            );

            menuRect(
                640,488,330,2,
                glm::vec3(.45f,.53f,.43f)
            );

            const char* labels[]={
                "START GAME",
                "CONTROLS",
                "SETTINGS",
                "EXIT GAME"
            };

            if(upPressed)
                selectedMenu=(selectedMenu+3)%4;

            if(downPressed)
                selectedMenu=(selectedMenu+1)%4;

            int action=-1;

            for(int item=0;item<4;item++) {
                float y=427-item*78.0f;

                bool hover=
                mouseX>=460 &&
                mouseX<=820 &&
                mouseY>=y-28 &&
                mouseY<=y+28;

                bool highlighted=
                hover || selectedMenu==item;

                glm::vec3 border=
                highlighted?
                glm::vec3(.71f,.79f,.68f):
                glm::vec3(.26f,.35f,.27f);

                menuRect(
                    640,y,364,58,border
                );

                menuRect(
                    640,y,360,54,
                    highlighted?ivory:dark
                );

                float tx=
                640-
                std::string(labels[item]).size()*
                7.0f;

                menuText(
                    labels[item],
                    tx,y+11,2.35f,
                    highlighted?dark:ivory
                );

                if(hover && clicked)
                    action=item;
            }

            if(activate)
                action=selectedMenu;

            if(action==0) {

                beachScene=true;

                playerPos=beachPos;
                yaw=beachYaw;
                pitch=beachPitch;

                playerFacing=std::atan2(
                    std::sin(yaw),
                    -std::cos(yaw)
                );

                cameraView=CameraView::Perspective;

                menuRunning=false;
            }

            if(action==1)
                menuPage=1;

            if(action==2)
                menuPage=2;

            if(action==3)
                glfwSetWindowShouldClose(
                window,true
            );
}
