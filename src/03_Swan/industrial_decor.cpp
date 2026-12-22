#include "game.h"

void Game::drawIndustrialDecor() {


        glm::vec3 conduitColor(
            .22f,.25f,.23f
        );


        for(int cable=0;cable<3;cable++) {
            float y=2.40f+cable*.095f;

            swanDetail(
                {-2.35f,y,-2.87f},
                {2.55f,.035f,.035f},
                conduitColor
            );


            for(int clip=0;clip<6;clip++) {
                swanDetail(
                    {
                        -3.50f+clip*.46f,
                        y,
                        -2.85f
                },
                    {.048f,.065f,.025f},
                    {.40f,.41f,.36f}
                );
            }
        }


        swanDetail(
            {-3.60f,2.16f,-2.83f},
            {.26f,.32f,.11f},
            {.30f,.33f,.29f}
        );

        swanDetail(
            {-3.60f,2.16f,-2.762f},
            {.22f,.28f,.025f},
            {.37f,.39f,.34f}
        );


        for(int sx=-1;sx<=1;sx+=2) {
            for(int sy=-1;sy<=1;sy+=2) {
                swanDetail(
                    {
                        -3.60f+sx*.085f,
                        2.16f+sy*.115f,
                        -2.745f
                },
                    {.024f,.024f,.012f},
                    {.12f,.13f,.12f}
                );
            }
        }


        for(int cable=0;cable<2;cable++) {
            swanDetail(
                {
                    -3.56f-cable*.08f,
                    1.54f,
                    -2.87f
            },
                {.033f,1.0f,.033f},
                conduitColor
            );
        }



        swanDetail(
            {-6.0f,2.48f,-2.32f},
            {.76f,.38f,.05f},
            {.25f,.28f,.25f}
        );

        swanDetail(
            {-6.0f,2.48f,-2.285f},
            {.67f,.29f,.025f},
            {.045f,.055f,.045f}
        );


        for(int slat=0;slat<7;slat++) {
            swanDetail(
                {
                    -6.0f,
                    2.36f+slat*.04f,
                    -2.26f
            },
                {.66f,.022f,.025f},
                {.32f,.35f,.31f}
            );
        }



        swanDetail(
            {4.79f,2.25f,3.70f},
            {.026f,.29f,.58f},
            {.22f,.23f,.19f}
        );

        for(int stripe=0;stripe<6;stripe++) {
            swanDetail(
                {
                    4.771f,
                    2.25f,
                    3.45f+stripe*.10f
            },
                {.013f,.23f,.047f},
                {.73f,.55f,.12f}
            );
        }

}
