#include "game.h"

void Game::drawSwanParticles(double now,bool objectsFlying,float electromagneticPulse,glm::vec3 cameraPos,glm::vec3 renderTarget,glm::vec3 renderUp) {

    {
        glm::mat4 particleFacing=glm::inverse(
            glm::lookAt(
            cameraPos,renderTarget,renderUp
        )
        );

        particleFacing[3]=glm::vec4(0,0,0,1);

        auto drawParticle=[&](
            glm::vec3 position,
            glm::vec3 scale
        ) {
            glm::mat4 pose=
            glm::translate(glm::mat4(1),position)*
            particleFacing;

            smokeQuad.draw(
                shader,glm::scale(pose,scale)
            );
        };

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        shader.setFloat("smokeTime",float(now));


        if(flashlightOn) {
            shader.setInt("swanParticleType",3);
            shader.setFloat("swanParticleOpacity",.22f);

            for(int i=0;i<40;i++) {
                float seed=i*2.39996f;

                glm::vec3 position(
                    playerPos.x+
                    std::sin(seed+float(now)*.12f)*
                    (1.0f+i%4*.4f),

                    .4f+
                    std::fmod(
                    i*.137f+float(now)*.025f,2.5f
                ),

                    playerPos.z+
                    std::cos(seed+float(now)*.10f)*
                    (1.0f+i%5*.3f)
                );

                glm::vec3 offset=position-playerPos;
                float distance=glm::length(offset);

                if(distance<.1f) continue;

                float alignment=glm::dot(
                    offset/distance,
                    lookDirection(yaw,pitch)
                );

                if(alignment>.91f)
                    drawParticle(
                    position,
                    glm::vec3(.016f+i%3*.004f)
                );
            }
        }


        shader.setInt("swanParticleType",4);
        shader.setFloat("swanParticleOpacity",.48f);

        for(int i=0;i<4;i++) {
            float age=std::fmod(
                float(now)+i*.65f,2.6f
            );

            if(age<.74f)
                drawParticle(
                glm::vec3(
                3.85f,
                2.95f-4.9f*age*age,
                3.5f
            ),
                glm::vec3(.018f,.045f,.018f)
            );
        }

        if(horrorActive && objectsFlying) {

            glBlendFunc(GL_SRC_ALPHA,GL_ONE);

            shader.setInt("swanParticleType",1);
            shader.setFloat(
                "swanParticleOpacity",
                electromagneticPulse*.85f
            );

            for(int i=0;i<44;i++) {
                float seed=i*2.39996f;

                float age=std::fmod(
                    float(horrorTime)*1.6f+i*.137f,
                    1.0f
                );

                if(age>.45f) continue;

                glm::vec3 source=
                i%2==0?
                glm::vec3(4.05f,1.45f,1.6f):
                glm::vec3(2.4f,1.30f,-1.0f);

                glm::vec3 position=source+glm::vec3(
                    std::sin(seed)*age*.85f,
                    age*.75f-age*age*1.4f,
                    std::cos(seed)*age*.85f
                );

                drawParticle(
                    position,
                    glm::vec3(.018f,.065f,.018f)
                );
            }


            glBlendFunc(
                GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA
            );

            shader.setInt("swanParticleType",2);

            shader.setFloat(
                "swanParticleOpacity",
                electromagneticPulse*.13f
            );

            for(int i=0;i<24;i++) {
                float age=std::fmod(
                    float(horrorTime)*.45f+i*.073f,1.0f
                );

                glm::vec3 position(
                    4.0f-age*1.6f,
                    2.35f+age*.65f+
                    std::sin(i*2.4f)*.15f,
                    3.7f+
                    std::cos(i*2.4f)*age*.35f
                );

                drawParticle(
                    position,
                    glm::vec3(.15f+age*.45f)
                );
            }
        }

        shader.setInt("swanParticleType",0);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
}
