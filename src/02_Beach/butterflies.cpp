#include "game.h"

void Game::drawButterflies(float wildlifeTime) {


        for(int butterfly=0;
            butterfly<10;
            butterfly++) {
            float seed=butterfly*2.39996f;

            float phase=
            wildlifeTime*
            (.8f+(butterfly%3)*.17f)+
            seed;

            float side=
            butterfly%2==0?-1.0f:1.0f;

            glm::vec3 position(
                side*(10.0f+
                (butterfly%5)*1.8f)+
                std::sin(phase)*.8f,

                .65f+
                (butterfly%4)*.28f+
                std::sin(phase*2.1f)*.22f,

                13.0f+
                (butterfly%5)*2.0f+
                std::cos(phase*.8f)*1.2f
            );

            glm::mat4 butterflyPose=
            glm::translate(
                glm::mat4(1),position
            );

            butterflyPose=glm::rotate(
                butterflyPose,
                phase+.5f,
                glm::vec3(0,1,0)
            );

            glm::vec3 wingColor=
            butterfly%3==0?
            glm::vec3(.94f,.58f,.12f):
            butterfly%3==1?
            glm::vec3(.16f,.50f,.78f):
            glm::vec3(.92f,.83f,.44f);

            float flap=
            std::sin(
                wildlifeTime*18.0f+
                seed
            )*1.10f;


            wildlifePart(
                butterflyPose,
                {0,0,0},
                {.019f,.025f,.10f},
                {.13f,.10f,.075f},
                0
            );

            for(int wing=-1;
                wing<=1;
                wing+=2) {
                glm::mat4 wingPose=
                glm::rotate(
                    butterflyPose,
                    wing*flap,
                    glm::vec3(0,0,1)
                );


                wildlifePart(
                    wingPose,
                    {wing*.049f,0,.015f},
                    {.095f,.008f,.11f},
                    wingColor,
                    0
                );


                wildlifePart(
                    wingPose,
                    {wing*.035f,0,-.05f},
                    {.065f,.008f,.065f},
                    wingColor*.76f,
                    0
                );


                wildlifePart(
                    wingPose,
                    {wing*.091f,.002f,.015f},
                    {.015f,.009f,.095f},
                    {.16f,.12f,.09f},
                    0
                );
            }
        }
}
