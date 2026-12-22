#include "game.h"

void Game::drawUndergrowth() {

    for(int plant=0;plant<28;plant++) {
        float seed=plant*2.39996f;
        float side=plant%2==0?-1.0f:1.0f;

        float x=side*(
            10.0f+(plant%7)*1.55f
        );

        float z=15.0f+
        (plant/7)*7.0f+
        std::sin(seed)*2.0f;

        float size=
        .45f+(plant%5)*.12f;

        for(int leaf=0;leaf<7;leaf++) {
            float angle=
            seed+leaf*.897598f;

            glm::vec3 color(
                .12f+(leaf%3)*.035f,
                .28f+(plant%4)*.035f,
                .075f+(leaf%2)*.025f
            );


            for(int segment=0;
                segment<4;
                segment++) {
                float t=(segment+.5f)/4.0f;
                float radius=t*size;

                glm::vec3 center(
                    x+std::cos(angle)*radius,

                    .10f+
                    std::sin(t*3.14159f)*
                    size*.70f,

                    z-std::sin(angle)*radius
                );

                naturalPiece(
                    center,
                    {
                        size*.31f,
                        .025f,
                        size*.14f*(1.1f-t*.6f)
                },
                    color,
                    angle,
                    (.5f-t)*.9f
                );
            }
        }
    }


    for(int rock=0;rock<24;rock++) {
        float seed=rock*2.39996f;

        float x=(rock%2==0?-1:1)*
        (8.5f+(rock%8)*1.7f);

        float z=12.0f+
        (rock/8)*11.0f+
        std::sin(seed)*2.8f;

        float size=
        .18f+(rock%5)*.12f;

        glm::vec3 color=
        glm::vec3(.31f,.33f,.27f)*
        (.80f+(rock%4)*.09f);

        naturalPiece(
            {x,size*.12f,z},
            {size,size*.45f,size*.72f},
            color,
            seed,.15f
        );

        naturalPiece(
            {x+.04f,size*.28f,z},
            {size*.65f,size*.24f,size*.53f},
            color*1.08f,
            seed+.5f,.08f
        );
    }


    for(int branch=0;branch<9;branch++) {
        float seed=branch*2.39996f;

        float x=(branch%2==0?-1:1)*
        (12.0f+(branch%4)*2.0f);

        float z=14.0f+branch*3.5f;

        naturalPiece(
            {x,.09f,z},
            {1.5f+(branch%3)*.45f,.18f,.16f},
            {.29f,.20f,.12f},
            seed,.04f
        );

        naturalPiece(
            {x+.25f,.12f,z+.15f},
            {.58f,.08f,.08f},
            {.35f,.24f,.14f},
            seed+.75f,.20f
        );
    }

}
