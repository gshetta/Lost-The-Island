#include "game.h"

void Game::drawVaccineAnimation(glm::mat4 medicalFrame) {
        auto medPose=[&](float x,float y,float z) {
            return glm::translate(
                medicalFrame,glm::vec3(x,y,z)
            );
        };

        float present=0,fill=0;

        if(cupboardInteracting) {
            present=smoothProgress(
                float((cupboardTime-2.0)/1.5)
            );

            fill=smoothProgress(
                float((cupboardTime-4.0)/3.0)
            );

            if(cupboardTime>8.0)
                fill*=1-smoothProgress(
                float((cupboardTime-8.0)/1.0)
            );

            if(cupboardTime>9.0)
                present*=1-smoothProgress(
                float((cupboardTime-9.0)/1.3)
            );
        }


        glm::mat4 vialPose=medPose(
            .175f-.25f*present,
            -.252f+.27f*present,
            -.025f+.40f*present
        );

        medicalCylinder(
            vialPose,.073f,.13f,
            {.49f,.57f,.52f}
        );


        float liquidHeight=.073f-.062f*fill;

        medicalCylinder(
            glm::translate(
            vialPose,
            glm::vec3(
            0,-.061f+liquidHeight*.5f,0
        )
        ),
            .075f,liquidHeight,
            {.61f,.67f,.23f}
        );


        shader.setMat4("model",glm::scale(
            glm::translate(
            vialPose,glm::vec3(0,.010f,0)
        ),
            glm::vec3(.078f,.048f,.078f)
        ));

        shader.setVec3(
            "baseColor",glm::vec3(.85f)
        );

        shader.setInt("hasTexture",true);
        medicalBottles[0]->Draw(shader);
        shader.setInt("hasTexture",false);

        medicalCylinder(
            glm::translate(
            vialPose,glm::vec3(0,.071f,0)
        ),
            .057f,.015f,
            {.55f,.58f,.57f}
        );


        glm::mat4 syringePose=medPose(
            .155f-.23f*present,
            -.305f+.485f*present,
            .055f+.32f*present
        );

        syringePose=glm::rotate(
            syringePose,
            glm::radians(90.0f*(1-present)),
            glm::vec3(0,0,1)
        );


        medicalCylinder(
            syringePose,.043f,.115f,
            {.58f,.64f,.61f}
        );

        float syringeLiquid=.003f+.085f*fill;

        medicalCylinder(
            glm::translate(
            syringePose,glm::vec3(
            0,-.056f+syringeLiquid*.5f,0
        )
        ),
            .045f,syringeLiquid,
            {.61f,.67f,.23f}
        );


        medicalCylinder(
            glm::translate(
            syringePose,
            glm::vec3(0,.072f+.065f*fill,0)
        ),
            .012f,.075f,
            {.72f,.75f,.73f}
        );

        medicalCylinder(
            glm::translate(
            syringePose,
            glm::vec3(0,.112f+.065f*fill,0)
        ),
            .045f,.009f,
            {.77f,.79f,.76f}
        );


        medicalCylinder(
            glm::translate(
            syringePose,glm::vec3(0,.058f,0)
        ),
            .063f,.009f,
            {.74f,.77f,.74f}
        );


        medicalCylinder(
            glm::translate(
            syringePose,glm::vec3(0,-.084f,0)
        ),
            .004f,.055f,
            {.67f,.70f,.69f}
        );

}
