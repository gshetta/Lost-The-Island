#include "game.h"

void Game::drawSleepingTent() {
    glm::vec3 sleepingTent(5,0,6);


    for(int bed=0;bed<2;bed++) {
        float x=bed==0?-.95f:.95f;


        tentProp(
            sleepingTent,
            {x,.035f,0},
            {.82f,.07f,1.80f},
            {.27f,.31f,.24f}
        );


        tentProp(
            sleepingTent,
            {x,.115f,0},
            {.78f,.10f,1.75f},
            {.67f,.65f,.53f}
        );


        tentProp(
            sleepingTent,
            {x,.21f,-.65f},
            {.61f,.16f,.34f},
            {.83f,.81f,.70f}
        );


        glm::vec3 blanket=
        bed==0?
        glm::vec3(.30f,.40f,.47f):
        glm::vec3(.44f,.32f,.22f);

        tentProp(
            sleepingTent,
            {x,.19f,.37f},
            {.79f,.065f,.91f},
            blanket
        );


        for(int fold=0;fold<5;fold++) {
            tentProp(
                sleepingTent,
                {
                    x,
                    .226f,
                    .01f+fold*.17f
            },
                {.77f,.012f,.025f},
                blanket*.76f
            );
        }


        tentProp(
            sleepingTent,
            {x,.17f,1.05f},
            {.43f,.34f,.35f},
            {.19f,.23f,.20f}
        );

        tentProp(
            sleepingTent,
            {x,.345f,1.05f},
            {.33f,.025f,.09f},
            {.11f,.12f,.10f}
        );
    }


    for(int shoe=0;shoe<4;shoe++) {
        tentProp(
            sleepingTent,
            {
                -.24f+shoe*.16f,
                .055f,
                .96f
        },
            {.13f,.11f,.28f},
            {.18f,.17f,.14f}
        );
    }

}

void Game::tentProp(glm::vec3 tent,glm::vec3 local,glm::vec3 dimensions,glm::vec3 color) {

        glm::vec3 position(
            tent.x-local.x,
            local.y,
            tent.z-local.z
        );

        drawBox(
            position,
            dimensions,
            color,false
        );
}
