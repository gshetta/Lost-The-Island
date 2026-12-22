#include "game.h"

void Game::drawCampfire(double now,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up) {

    for(int stone=0;stone<12;stone++) {
        float a=stone*6.2831853f/12.0f;

        drawBox(
            {1.0f+std::cos(a)*.48f,
                .09f,
                5.0f+std::sin(a)*.48f},

            {.23f,.18f,.23f},
            {.28f,.26f,.23f},
            false
        );
    }


    drawBox(
        {1.0f,.14f,5.0f},
        {.70f,.13f,.15f},
        {.20f,.10f,.045f},
        false
    );

    drawBox(
        {1.0f,.19f,5.0f},
        {.15f,.13f,.70f},
        {.24f,.12f,.05f},
        false
    );


    if(beachFireLevel>0) {
        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,GL_ONE
        );

        glDepthMask(GL_FALSE);

        shader.setInt("flareEffect",true);

        glm::mat4 fireFacing=
        glm::inverse(
            glm::lookAt(cameraPos,target,up)
        );

        fireFacing[3]=glm::vec4(0,0,0,1);

        for(int particle=0;particle<24;particle++) {
            float life=std::fmod(
                float(now)*1.7f+
                particle*.137f,
                1.0f
            );

            float angle=particle*2.39996f;
            float radius=.18f*(1.0f-life);

            glm::vec3 firePoint(
                1.0f+std::cos(angle)*radius,
                .22f+life*.85f,
                5.0f+std::sin(angle)*radius
            );

            glm::mat4 pose=
            glm::translate(
                glm::mat4(1),firePoint
            )*fireFacing;

            smokeQuad.draw(
                shader,
                glm::scale(
                pose,
                glm::vec3(
                .32f*(1.0f-life)+.06f
            )
            )
            );
        }

        shader.setInt("flareEffect",false);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
}

void Game::drawBeachGround(double now) {

    unsigned int oldBoxTexture=box.textures[0].id;box.textures[0].id=beachSand;
    drawBox({0,-.12f,80},{260,.2f,196},{1,1,.92f},true);
    box.textures[0].id=oldBoxTexture;
    shader.setInt("beachWater",true);shader.setFloat("beachTime",float(now));
    drawBox({0,-.11f,-198},{500,.1f,360},{.12f,.42f,.49f},false);
    shader.setInt("beachWater",false);

}
