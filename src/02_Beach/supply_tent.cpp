#include "game.h"

void Game::drawSupplyTent() {
    glm::vec3 supplyTent(13,0,6);



    for(int shelf=0;shelf<3;shelf++) {
        tentProp(
            supplyTent,
            {0,.16f+shelf*.36f,-.72f},
            {3.35f,.065f,.49f},
            {.43f,.30f,.17f}
        );
    }


    for(int post=-1;post<=1;post++) {
        tentProp(
            supplyTent,
            {post*1.61f,.45f,-.72f},
            {.085f,.90f,.085f},
            {.29f,.20f,.11f}
        );
    }


    for(int package=0;package<15;package++) {
        int row=package/5;
        int column=package%5;

        glm::vec3 color=
        package%3==0?
        glm::vec3(.69f,.59f,.34f):
        package%3==1?
        glm::vec3(.53f,.24f,.16f):
        glm::vec3(.62f,.63f,.56f);

        tentProp(
            supplyTent,
            {
                -1.30f+column*.64f,
                .30f+row*.36f,
                -.72f
        },
            {.25f,.21f,.30f},
            color
        );

        tentProp(
            supplyTent,
            {
                -1.30f+column*.64f,
                .30f+row*.36f,
                -.563f
        },
            {.18f,.10f,.012f},
            {.83f,.79f,.64f}
        );
    }


    tentProp(
        supplyTent,
        {-1.65f,.20f,.36f},
        {.65f,.40f,.48f},
        {.70f,.70f,.64f}
    );


    tentProp(
        supplyTent,
        {-1.65f,.405f,.36f},
        {.25f,.012f,.075f},
        {.66f,.065f,.045f}
    );

    tentProp(
        supplyTent,
        {-1.65f,.407f,.36f},
        {.075f,.012f,.25f},
        {.66f,.065f,.045f}
    );


    for(int container=0;container<3;container++) {
        float z=-.05f+container*.40f;

        tentProp(
            supplyTent,
            {1.75f,.24f,z},
            {.37f,.48f,.32f},
            {.36f,.45f,.39f}
        );

        tentProp(
            supplyTent,
            {1.75f,.50f,z},
            {.18f,.065f,.10f},
            {.16f,.20f,.17f}
        );
    }

}
