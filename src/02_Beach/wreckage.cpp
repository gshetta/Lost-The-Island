#include "game.h"

void Game::drawWreckage() {


    placeBeach(
        beachPlane,
        {-11,0,-5},
        23.0f,
        glm::radians(12.0f)
    );


    for(int piece=0;piece<38;piece++) {
        float seed=piece*2.39996f;

        float x=-11.0f+
        std::sin(seed)*
        (7.0f+(piece%5)*.7f);

        float z=-5.0f+
        std::cos(seed)*
        (4.0f+(piece%6)*.65f);

        x=std::clamp(
            x,-21.0f,-2.0f
        );

        z=std::clamp(
            z,-14.0f,1.0f
        );

        float length=
        .12f+(piece%7)*.11f;

        float width=
        .08f+(piece%5)*.08f;

        glm::vec3 color=
        piece%4==0?
        glm::vec3(.22f,.29f,.31f):
        glm::vec3(.58f,.60f,.57f);

        drawBox(
            {x,.015f,z},
            {length,.055f,width},
            color,
            false
        );


        if(piece%3==0) {
            drawBox(
                {x,.049f,z},
                {length*.65f,.012f,.025f},
                {.28f,.30f,.30f},
                false
            );
        }
    }




    auto rescueStroke=[&](
        float x1,float z1,
        float x2,float z2
    ) {
        bool horizontal=
        std::abs(x2-x1)>
        std::abs(z2-z1);

        float length=horizontal?
        std::abs(x2-x1):
        std::abs(z2-z1);

        glm::vec3 center(
            (x1+x2)*.5f,
            -.008f,
            (z1+z2)*.5f
        );


        drawBox(
            center,
            horizontal?
            glm::vec3(length+.65f,.045f,.88f):
            glm::vec3(.88f,.045f,length+.65f),
            {.68f,.51f,.30f},
            false
        );


        center.y=.018f;

        drawBox(
            center,
            horizontal?
            glm::vec3(length+.42f,.018f,.52f):
            glm::vec3(.52f,.018f,length+.42f),
            {.25f,.17f,.085f},
            false
        );


        int sections=std::max(
            2,int(length/.28f)
        );

        for(int i=0;i<=sections;i++) {
            float t=float(i)/sections;

            float px=x1+(x2-x1)*t;
            float pz=z1+(z2-z1)*t;

            float irregular=
            std::sin(i*2.39996f)*.055f;

            for(int side=-1;
                side<=1;
                side+=2) {
                float offset=
                side*(.37f+irregular);

                glm::vec3 mound(
                    px+(horizontal?0:offset),
                    .022f,
                    pz+(horizontal?offset:0)
                );

                drawBox(
                    mound,
                    {
                        .19f+(i%3)*.035f,
                        .045f+(i%4)*.009f,
                        .19f+(i%2)*.04f
                },
                    {.65f,.48f,.28f},
                    false
                );

                if(i%5==0) {
                    mound.y=.067f;

                    drawBox(
                        mound,
                        {.13f,.075f,.11f},
                        {.32f,.29f,.24f},
                        false
                    );
                }
            }
        }
    };


    float sosTop=-13.5f;
    float sosMiddle=-11.0f;
    float sosBottom=-8.5f;


    rescueStroke(1.0f,sosTop,4.0f,sosTop);
    rescueStroke(1.0f,sosTop,1.0f,sosMiddle);
    rescueStroke(1.0f,sosMiddle,4.0f,sosMiddle);
    rescueStroke(4.0f,sosMiddle,4.0f,sosBottom);
    rescueStroke(1.0f,sosBottom,4.0f,sosBottom);


    rescueStroke(5.5f,sosTop,8.5f,sosTop);
    rescueStroke(5.5f,sosTop,5.5f,sosBottom);
    rescueStroke(8.5f,sosTop,8.5f,sosBottom);
    rescueStroke(5.5f,sosBottom,8.5f,sosBottom);


    rescueStroke(10.0f,sosTop,13.0f,sosTop);
    rescueStroke(10.0f,sosTop,10.0f,sosMiddle);
    rescueStroke(10.0f,sosMiddle,13.0f,sosMiddle);
    rescueStroke(13.0f,sosMiddle,13.0f,sosBottom);
    rescueStroke(10.0f,sosBottom,13.0f,sosBottom);
    shader.setInt("beachFabric",true);
    placeBeach(blueShelter,{5,0,6},5.3f,glm::radians(180.0f));
    placeBeach(whiteShelter,{13,0,6},6.5f,glm::radians(180.0f));
    placeBeach(greyShelter,{15,0,-2},4.0f,glm::radians(180.0f));
    shader.setInt("beachFabric",false);

}
