#include "game.h"

void Game::drawJungle() {
    shader.setInt("beachFoliage",true);


    for(int row=0;row<10;row++) {
        float z=23.0f+row*6.0f;

        bool deep=row>=5;

        float leftExtent=(deep?52.0f:40.0f)+
        3.5f*std::sin(row*1.7f);

        float rightExtent=(deep?52.0f:40.0f)+
        3.5f*std::cos(row*2.1f);

        float leftX=-leftExtent*.5f-4.0f;
        float rightX=rightExtent*.5f+4.0f;

        float leftAngle=glm::radians(
            4.0f*std::sin(row*2.3f)
        );

        float rightAngle=glm::radians(
            4.0f*std::cos(row*1.8f)
        );



        if(deep) {
            leftX+=2.5f;
            rightX-=2.5f;
        }

        placeBeach(
            beachJungle,
            {leftX,0,z},
            leftExtent,
            leftAngle
        );

        placeBeach(
            beachJungle,
            {rightX,0,z+2.5f},
            rightExtent,
            rightAngle
        );
    }


    placeBeach(beachJungle,{-48,0,34},46,glm::radians(-4.0f));
    placeBeach(beachJungle,{48,0,34},46,glm::radians(4.0f));
    placeBeach(beachJungle,{-52,0,56},54,glm::radians(-6.0f));
    placeBeach(beachJungle,{52,0,56},54,glm::radians(6.0f));


    placeBeach(beachJungle,{-34,0,76},68,glm::radians(-7.0f));
    placeBeach(beachJungle,{34,0,78},68,glm::radians(7.0f));
    placeBeach(beachJungle,{-26,0,90},72,glm::radians(-5.0f));
    placeBeach(beachJungle,{26,0,92},72,glm::radians(5.0f));


    placeBeach(beachJungle,{0,0,102},108,0);
    placeBeach(beachJungle,{0,0,114},114,0);
    shader.setInt("beachFoliage",false);


    if(!blackRock.meshes.empty()) {
        float shipScale=26.0f/3.5f;

        glm::mat4 shipPose=glm::translate(
            glm::mat4(1),
            glm::vec3(
            0,
            blackRock.size.y*shipScale*.5f-1.2f,
            74.0f
        )
        );

        shipPose=glm::rotate(
            shipPose,
            glm::radians(18.0f),
            glm::vec3(0,1,0)
        );

        shipPose=glm::rotate(
            shipPose,
            glm::radians(8.0f),
            glm::vec3(0,0,1)
        );

        blackRock.draw(
            shader,
            glm::scale(
            shipPose,
            glm::vec3(shipScale)
        )
        );
    }
}
