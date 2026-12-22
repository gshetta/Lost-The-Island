#include "game.h"

void Game::drawCupboard(float visibleCupboardAngle) {
    glm::mat4 cupboardPlacement=glm::scale(
        glm::rotate(glm::translate(glm::mat4(1),{-8.7f,1.60f,-.8f}),
        glm::radians(90.0f),glm::vec3(0,1,0)),glm::vec3(.80f/3.5f));
    shader.setInt("hasTexture",true);
    shader.setVec3("baseColor",glm::vec3(1));
    shader.setMat4("model",cupboardPlacement);
    cupboardBody.Draw(shader);


    {
        glm::mat4 medicalFrame=glm::rotate(
            glm::translate(
            glm::mat4(1),
            glm::vec3(-8.7f,1.60f,-.8f)
        ),
            glm::radians(90.0f),
            glm::vec3(0,1,0)
        );

        auto medPose=[&](float x,float y,float z) {
            return glm::translate(
                medicalFrame,glm::vec3(x,y,z)
            );
        };

        auto medBox=[&](
            glm::mat4 pose,
            glm::vec3 size,
            glm::vec3 color
        ) {
            shader.setMat4(
                "model",glm::scale(pose,size)
            );

            shader.setInt("hasTexture",false);
            shader.setInt(
                "architecturalSurface",false
            );

            shader.setVec3("baseColor",color);
            box.Draw(shader);
        };


        medBox(
            medPose(0,0,-.120f),
            {.45f,.70f,.016f},
            {.25f,.28f,.27f}
        );


        for(float level:{-.335f,-.105f,.125f}) {
            medBox(
                medPose(0,level,-.005f),
                {.455f,.016f,.225f},
                {.66f,.69f,.65f}
            );
        }

        float inspectionLight=0;

        if(cupboardInteracting) {
            inspectionLight=smoothProgress(
                float((cupboardTime-1.0)/.6)
            );

            inspectionLight*=1-smoothProgress(
                float((cupboardTime-10.3)/.6)
            );
        }


        shader.setInt(
            "unlit",inspectionLight>.5f
        );

        medBox(
            medPose(0,.331f,-.025f),
            {.36f,.024f,.065f},
            glm::mix(
            glm::vec3(.30f),
            glm::vec3(.88f,1.0f,.94f),
            inspectionLight
        )
        );

        shader.setInt("unlit",false);


        for(int i=0;i<3;i++) {
            medicalBottle(
                i%2,
                medPose(
                -.145f+i*.105f,
                .202f,-.035f
            ),
                .073f,.135f
            );
        }


        for(int i=0;i<4;i++) {
            medicalBottle(
                2+i%2,
                medPose(
                -.165f+i*.11f,
                -.020f,-.03f
            ),
                .085f,.15f
            );
        }


        evidencePackage.textures[0].id=
        medicalTextures[4];

        shader.setMat4("model",glm::scale(
            medPose(-.10f,-.255f,-.01f),
            glm::vec3(.21f,.135f,.16f)
        ));

        shader.setVec3(
            "baseColor",glm::vec3(.85f)
        );

        shader.setInt("hasTexture",true);
        evidencePackage.Draw(shader);
        shader.setInt("hasTexture",false);

        drawVaccineAnimation(medicalFrame);

        evidencePackage.textures[0].id=
        evidenceTextures[0];

        shader.setInt("hasTexture",true);
        shader.setVec3("baseColor",glm::vec3(1));
        shader.setInt("unlit",false);
    }
    glm::vec3 hinge(1.06854f,0,.59864f);
    glm::mat4 doorRotation=glm::translate(glm::mat4(1),hinge);
    doorRotation=glm::rotate(doorRotation,visibleCupboardAngle,glm::vec3(0,1,0));
    doorRotation=glm::translate(doorRotation,-hinge);
    shader.setMat4("model",cupboardPlacement*doorRotation);
    cupboardDoor.Draw(shader);
}
