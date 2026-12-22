#include "game.h"

void Game::drawSecurityPanel() {

    {
        int securityState=0;

        if(bunkerInteracting) {
            if(bunkerTime>=.6 && bunkerTime<2.4)
                securityState=1;

            if(bunkerTime>=2.4 && bunkerTime<6.5)
                securityState=2;

            if(bunkerTime>=6.5 && bunkerTime<8.4)
                securityState=1;
        }


        drawBox(
            {2.42f,1.55f,4.79f},
            {.42f,.68f,.15f},
            {.13f,.16f,.15f},
            false
        );

        drawBox(
            {2.42f,1.55f,4.70f},
            {.36f,.60f,.035f},
            {.23f,.26f,.24f},
            false
        );


        for(int side=0;side<4;side++) {
            drawBox(
                {
                    2.42f+(side%2?.16f:-.16f),
                    1.55f+(side/2?.27f:-.27f),
                    4.67f
            },
                {.018f,.018f,.012f},
                {.56f,.59f,.56f},
                false
            );
        }


        glm::mat4 panelEmblem=glm::rotate(
            glm::translate(
            glm::mat4(1),
            glm::vec3(2.42f,1.75f,4.665f)
        ),
            glm::radians(180.0f),
            glm::vec3(0,1,0)
        );

        shader.setMat4(
            "model",
            glm::scale(
            panelEmblem,glm::vec3(.125f)
        )
        );

        shader.setInt("hasTexture",true);
        shader.setVec3("baseColor",glm::vec3(.75f));
        swanEmblem.Draw(shader);


        drawBox(
            {2.42f,1.57f,4.665f},
            {.30f,.085f,.016f},
            {.008f,.015f,.011f},
            false
        );

        const glm::vec3 statusColors[]={
            {1.0f,.055f,.025f},
            {1.0f,.57f,.045f},
            {.045f,.95f,.19f}
        };

        const char* statusText[]={
            "LOCKED","CYCLING","OPEN"
        };

        glm::mat4 statusPose=glm::rotate(
            glm::translate(
            glm::mat4(1),
            glm::vec3(2.535f,1.59f,4.650f)
        ),
            glm::radians(180.0f),
            glm::vec3(0,1,0)
        );

        drawLabel(
            shader,statusText[securityState],
            glm::scale(
            statusPose,glm::vec3(.004f)
        ),
            statusColors[securityState]
        );


        for(int lamp=0;lamp<3;lamp++) {
            glm::vec3 center(
                2.31f+lamp*.11f,
                1.43f,4.655f
            );

            shader.setInt("hasTexture",false);
            shader.setInt(
                "unlit",lamp==securityState
            );

            shader.setVec3(
                "baseColor",
                statusColors[lamp]*
                (lamp==securityState?1.0f:.12f)
            );

            shader.setMat4("model",glm::scale(
                glm::translate(glm::mat4(1),center),
                glm::vec3(.027f,.027f,.014f)
            ));

            alarmBulb.Draw(shader);
        }

        shader.setInt("unlit",false);
        shader.setInt("hasTexture",false);
    }
}
