#include "game.h"

void Game::drawWildlife(double now) {


    if(!horrorActive) {
        float wildlifeTime=float(now);

        drawBirds(wildlifeTime);
        drawButterflies(wildlifeTime);
    }

    shader.setInt("hasTexture",false);
    shader.setInt("unlit",false);
}

void Game::wildlifePart(const glm::mat4& parent,glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float angle) {
            glm::mat4 pose=glm::translate(
                parent,position
            );

            pose=glm::rotate(
                pose,angle,
                glm::vec3(0,0,1)
            );

            pose=glm::scale(
                pose,dimensions
            );

            shader.setMat4("model",pose);
            shader.setVec3("baseColor",color);
            shader.setInt("hasTexture",false);
            shader.setInt("unlit",false);
            box.Draw(shader);
}

void Game::drawBirds(float wildlifeTime) {


        for(int bird=0;bird<6;bird++) {
            float speed=
            .15f+(bird%3)*.035f;

            float phase=
            wildlifeTime*speed+
            bird*1.0471976f;

            float radius=
            15.0f+(bird%3)*3.0f;

            glm::vec3 position(
                std::cos(phase)*radius,
                7.0f+bird*.75f+
                std::sin(phase*2.0f)*.65f,
                -8.0f+
                std::sin(phase)*10.0f
            );

            glm::vec3 velocity(
                -std::sin(phase)*radius,
                0,
                std::cos(phase)*10.0f
            );

            float facing=std::atan2(
                velocity.x,
                velocity.z
            );

            glm::mat4 birdPose=
            glm::translate(
                glm::mat4(1),position
            );

            birdPose=glm::rotate(
                birdPose,facing,
                glm::vec3(0,1,0)
            );

            float flap=
            std::sin(
                wildlifeTime*7.0f+
                bird*1.7f
            )*.55f;


            wildlifePart(
                birdPose,
                {0,0,0},
                {.11f,.10f,.38f},
                {.80f,.81f,.76f},
                0
            );


            wildlifePart(
                birdPose,
                {0,.025f,.20f},
                {.085f,.09f,.10f},
                {.88f,.88f,.82f},
                0
            );


            wildlifePart(
                birdPose,
                {0,.012f,.28f},
                {.045f,.04f,.08f},
                {.65f,.48f,.15f},
                0
            );


            for(int side=-1;
                side<=1;
                side+=2) {
                glm::mat4 wingPose=
                glm::translate(
                    birdPose,
                    glm::vec3(side*.045f,0,0)
                );

                wingPose=glm::rotate(
                    wingPose,
                    side*flap,
                    glm::vec3(0,0,1)
                );

                wildlifePart(
                    wingPose,
                    {side*.19f,0,-.02f},
                    {.38f,.025f,.16f},
                    {.84f,.85f,.80f},
                    0
                );


                wildlifePart(
                    wingPose,
                    {side*.39f,0,-.055f},
                    {.14f,.023f,.095f},
                    {.19f,.21f,.20f},
                    -side*.12f
                );
            }


            wildlifePart(
                birdPose,
                {0,0,-.23f},
                {.14f,.025f,.16f},
                {.56f,.58f,.54f},
                0
            );
        }

}
