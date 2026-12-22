#include "game.h"

void Game::drawCampSupplies() {



    for(int seat=0;seat<3;seat++) {
        float angle=
        glm::radians(
            35.0f+seat*120.0f
        );

        float x=1.0f+
        std::cos(angle)*1.75f;

        float z=5.0f+
        std::sin(angle)*1.75f;

        glm::vec3 wood(.29f,.18f,.095f);

        drawBox(
            {x,.18f,z},
            {.68f,.36f,.32f},
            wood,false
        );

        drawBox(
            {x,.37f,z},
            {.73f,.055f,.37f},
            {.43f,.29f,.16f},
            false
        );
    }


    for(int crate=0;crate<5;crate++) {
        float x=17.5f+
        (crate%2)*.80f;

        float z=3.0f+
        (crate/2)*.85f;

        float height=
        .30f+(crate%3)*.10f;

        drawBox(
            {x,height*.5f,z},
            {.58f,height,.48f},
            {.40f,.27f,.14f},
            false
        );

        for(int band=-1;
            band<=1;
            band+=2) {
            drawBox(
                {
                    x+band*.22f,
                    height*.5f,
                    z-.25f
            },
                {.055f,height,.025f},
                {.25f,.17f,.09f},
                false
            );
        }

        drawBox(
            {x,height+.025f,z},
            {.62f,.05f,.52f},
            {.48f,.33f,.18f},
            false
        );
    }


    for(int bottle=0;bottle<6;bottle++) {
        float x=17.5f+
        (bottle%3)*.23f;

        float z=5.4f+
        (bottle/3)*.25f;

        drawBox(
            {x,.15f,z},
            {.15f,.30f,.15f},
            {.35f,.52f,.51f},
            false
        );

        drawBox(
            {x,.17f,z},
            {.154f,.09f,.154f},
            {.72f,.72f,.60f},
            false
        );

        drawBox(
            {x,.32f,z},
            {.08f,.045f,.08f},
            {.16f,.30f,.35f},
            false
        );
    }


    for(int layer=0;layer<3;layer++) {
        glm::vec3 color=
        layer==0?
        glm::vec3(.32f,.39f,.30f):
        layer==1?
        glm::vec3(.64f,.51f,.36f):
        glm::vec3(.35f,.43f,.51f);

        drawBox(
            {
                19.0f,
                .07f+layer*.105f,
                6.0f
        },
            {
                .75f-layer*.05f,
                .10f,
                .46f
        },
            color,
            false
        );
    }


    for(int plank=0;plank<14;plank++) {
        float x=-20.0f+
        (plank%7)*.65f;

        float z=3.0f+
        (plank/7)*1.4f+
        std::sin(plank*2.3f)*.5f;

        drawBox(
            {x,.035f,z},
            {
                .13f+(plank%3)*.045f,
                .07f,
                .45f+(plank%5)*.19f
        },
            {.38f,.27f,.16f},
            false
        );
    }
}
