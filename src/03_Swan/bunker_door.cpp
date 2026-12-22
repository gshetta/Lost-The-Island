#include "game.h"

void Game::drawBunkerDoor() {
    float doorScale=2.20f/bunkerDoor.size.y;
    glm::mat4 bunkerDoorPlacement=glm::translate(glm::mat4(1),{1.40f,1.10f,4.72f});
    bunkerDoorPlacement=glm::rotate(bunkerDoorPlacement,glm::radians(90.0f),glm::vec3(0,1,0));
    bunkerDoorPlacement=glm::scale(bunkerDoorPlacement,glm::vec3(doorScale));
    shader.setInt("hasTexture",true);
    shader.setVec3("baseColor",glm::vec3(1));
    shader.setMat4("model",bunkerDoorPlacement);
    bunkerFrame.Draw(shader);
    // Rotate around the hinge: T(pivot) * R * T(-pivot).
    glm::vec3 bunkerHinge(-.10f,0,.70f);
    glm::mat4 bunkerSwing=glm::translate(glm::mat4(1),bunkerHinge);
    bunkerSwing=glm::rotate(bunkerSwing,-glm::radians(82.0f)*bunkerOpening,glm::vec3(0,1,0));
    bunkerSwing=glm::translate(bunkerSwing,-bunkerHinge);
    shader.setMat4("model",bunkerDoorPlacement*bunkerSwing);
    bunkerLeaf.Draw(shader);
    glm::vec3 wheelPivot(.27f,-.18f,-.093f);
    glm::mat4 wheelSpin=glm::translate(glm::mat4(1),wheelPivot);
    wheelSpin=glm::rotate(wheelSpin,glm::radians(270.0f)*bunkerWheelTurn,glm::vec3(1,0,0));
    wheelSpin=glm::translate(wheelSpin,-wheelPivot);
    shader.setMat4("model",bunkerDoorPlacement*bunkerSwing*wheelSpin);
    bunkerWheel.Draw(shader);


    {
        auto lockPart=[&](
            glm::mat4 pose,
            glm::vec3 dimensions,
            glm::vec3 color
        ) {
            shader.setMat4(
                "model",glm::scale(pose,dimensions)
            );

            shader.setInt("hasTexture",false);
            shader.setInt("architecturalSurface",false);
            shader.setVec3("baseColor",color);
            box.Draw(shader);
        };

        for(int bolt=0;bolt<3;bolt++) {
            float retract=0;

            if(bunkerInteracting) {
                retract=smoothProgress(
                    float(
                    (bunkerTime-1.25-bolt*.22)/.60
                )
                );

                if(bunkerTime>6.5)
                    retract*=1-smoothProgress(
                    float(
                    (bunkerTime-6.5-bolt*.18)/.32
                )
                );
            }

            float y=-.98f+bolt*.98f;


            glm::mat4 housing=glm::translate(
                bunkerDoorPlacement*bunkerSwing,
                glm::vec3(.25f,y,-.66f)
            );

            lockPart(
                housing,
                {.12f,.18f,.29f},
                {.17f,.20f,.19f}
            );


            glm::mat4 boltPose=glm::translate(
                bunkerDoorPlacement*bunkerSwing,
                glm::vec3(
                .26f,y,
                -.79f+.25f*retract
            )
            );

            lockPart(
                boltPose,
                {.105f,.105f,.30f},
                {.61f,.65f,.63f}
            );
        }

        shader.setInt("hasTexture",true);
        shader.setVec3("baseColor",glm::vec3(1));
    }
    drawSecurityPanel();
}
