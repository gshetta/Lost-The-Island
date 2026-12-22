#include "game.h"

void Game::drawShoreDetails() {

    for(int pebble=0;pebble<65;pebble++) {
        float x=-20.0f+
        std::fmod(pebble*7.137f,40.0f);

        float z=-15.0f+
        std::fmod(pebble*2.719f,6.5f);


        if(x>.3f && x<14.0f &&
            z>-14.2f && z<-7.8f)
        continue;

        float size=
        .035f+(pebble%6)*.018f;

        naturalPiece(
            {x,.004f,z},
            {size,size*.65f,size*.8f},
            glm::vec3(
            .45f+(pebble%3)*.06f,
            .43f,
            .36f
        ),
            pebble*2.39996f,.16f
        );
    }


    for(int shell=0;shell<22;shell++) {
        float x=-19.0f+
        std::fmod(shell*5.713f,39.0f);

        float z=-14.8f+
        std::fmod(shell*1.613f,1.3f);

        float angle=shell*2.39996f;

        for(int ridge=0;ridge<5;ridge++) {
            float fanAngle=
            angle+(ridge-2)*.24f;

            naturalPiece(
                {
                    x+std::cos(fanAngle)*.035f,
                    .004f,
                    z-std::sin(fanAngle)*.035f
            },
                {.11f,.035f,.026f},
                {
                    .76f+ridge*.025f,
                    .66f+ridge*.025f,
                    .51f+ridge*.026f
            },
                fanAngle,.10f
            );
        }
    }


    for(int footprint=0;
        footprint<24;
        footprint++) {
        float x=-.55f+
        std::sin(footprint*.12f)*.55f+
        (footprint%2==0?-.14f:.14f);

        float z=-7.0f+footprint*.43f;


        naturalPiece(
            {x,-.011f,z},
            {.12f,.026f,.23f},
            {.49f,.38f,.24f},
            footprint%2==0?-.12f:.12f,
            0
        );

        naturalPiece(
            {x,-.010f,z+.09f},
            {.14f,.028f,.10f},
            {.51f,.40f,.26f},
            0,0
        );
    }

    shader.setInt("hasTexture",false);
    shader.setInt("unlit",false);
}

void Game::naturalPiece(glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float yawAngle,float tiltAngle) {
        glm::mat4 pose=glm::translate(
            glm::mat4(1),position
        );

        pose=glm::rotate(
            pose,yawAngle,
            glm::vec3(0,1,0)
        );

        pose=glm::rotate(
            pose,tiltAngle,
            glm::vec3(0,0,1)
        );

        pose=glm::scale(
            pose,dimensions
        );

        shader.setMat4("model",pose);
        shader.setVec3("baseColor",color);
        shader.setInt("hasTexture",false);
        shader.setInt("unlit",false);
        shader.setInt("architecturalSurface",false);

        box.Draw(shader);
}
