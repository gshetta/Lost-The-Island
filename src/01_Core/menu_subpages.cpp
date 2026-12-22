#include "game.h"

void Game::drawMenuSubpage(float mouseX,float mouseY,bool clicked,bool escapePressed,int& menuPage,int& selectedMenu) {
    glm::vec3 ivory(.86f,.90f,.83f),muted(.55f,.65f,.55f),dark(.045f,.075f,.052f);
            menuRect(
                640,402,880,586,
                glm::vec3(.21f,.29f,.22f)
            );

            menuRect(
                640,402,874,580,dark
            );

            if(menuPage==1) {
                menuText(
                    "CONTROLS",
                    530,660,4.0f,ivory
                );

                const char* controls[]={
                    "WASD         Move character",
                    "ARROW KEYS   Look / turn",
                    "E            Interact",
                    "V            First / third person",
                    "1 - 4        Camera views",
                    "H            Toggle horror",
                    "TAB          Switch scenes",
                    "F            Toggle flashlight",
                    "G            Flashlight intensity",
                    "L            Main light intensity",
                    "P            Secondary light",
                    "ESC          Exit game"
                };

                for(int i=0;i<12;i++) {
                    menuText(
                        controls[i],
                        292,600-i*33.0f,
                        2.0f,ivory
                    );
                }
            } else {
                menuText(
                    "SETTINGS",
                    530,660,4.0f,ivory
                );

                menuText(
                    "STARTING CAMERA",
                    330,550,2.8f,muted
                );

                for(int option=0;
                    option<2;
                    option++) {
                    float x=
                    435+option*410.0f;

                    bool chosen=
                    option==0?
                    !thirdPerson:thirdPerson;

                    bool hover=
                    std::abs(mouseX-x)<170 &&
                    std::abs(mouseY-470)<30;

                    menuRect(
                        x,470,340,58,
                        chosen||hover?ivory:dark
                    );

                    menuText(
                        option==0?
                        "FIRST PERSON":
                        "THIRD PERSON",
                        x-105,481,2.35f,
                        chosen||hover?dark:ivory
                    );

                    if(hover && clicked)
                        thirdPerson=option==1;
                }

                menuText(
                    "Camera can also be changed in-game.",
                    350,375,2.0f,muted
                );
            }

            bool backHover=
            std::abs(mouseX-640)<160 &&
            std::abs(mouseY-152)<26;

            menuRect(
                640,152,320,52,
                backHover?ivory:
                glm::vec3(.16f,.23f,.16f)
            );

            menuText(
                "BACK TO MENU",
                542,163,2.35f,
                backHover?dark:ivory
            );

            if((backHover && clicked) ||
                (escapePressed)) {
                menuPage=0;
                selectedMenu=0;
            }
}
