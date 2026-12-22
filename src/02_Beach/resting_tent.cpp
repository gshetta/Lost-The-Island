#include "game.h"

void Game::drawRestingTent() {
    glm::vec3 restingTent(15,0,-2);



    tentProp(
        restingTent,
        {0,.40f,-.52f},
        {1.75f,.10f,.40f},
        {.43f,.29f,.17f}
    );

    for(int leg=-1;leg<=1;leg+=2) {
        tentProp(
            restingTent,
            {leg*.70f,.19f,-.52f},
            {.13f,.38f,.32f},
            {.30f,.20f,.11f}
        );
    }


    for(int cushion=-1;cushion<=1;cushion+=2) {
        tentProp(
            restingTent,
            {cushion*.43f,.50f,-.52f},
            {.75f,.10f,.36f},
            {.39f,.40f,.31f}
        );
    }


    tentProp(
        restingTent,
        {1.0f,.28f,.25f},
        {.52f,.08f,.48f},
        {.48f,.32f,.17f}
    );

    tentProp(
        restingTent,
        {1.0f,.12f,.25f},
        {.27f,.24f,.27f},
        {.30f,.21f,.12f}
    );


    for(int book=0;book<3;book++) {
        tentProp(
            restingTent,
            {1.0f,.34f+book*.045f,.25f},
            {.22f,.04f,.17f},
            book%2==0?
            glm::vec3(.30f,.22f,.13f):
            glm::vec3(.29f,.36f,.31f)
        );
    }


    tentProp(
        restingTent,
        {-.97f,.06f,.25f},
        {.24f,.12f,.24f},
        {.17f,.22f,.19f}
    );

    tentProp(
        restingTent,
        {-.97f,.23f,.25f},
        {.16f,.24f,.16f},
        {.75f,.67f,.36f}
    );

    tentProp(
        restingTent,
        {-.97f,.39f,.25f},
        {.24f,.08f,.24f},
        {.17f,.22f,.19f}
    );

}
