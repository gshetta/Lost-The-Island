#include "game.h"

void Game::drawMenuBackground(float menuNow,int frameWidth,int frameHeight) {
        glBindFramebuffer(GL_FRAMEBUFFER,0);
        glViewport(0,0,frameWidth,frameHeight);

        glClearColor(.025f,.045f,.03f,1);
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        glDisable(GL_DEPTH_TEST);

        shader.use();

        shader.setMat4(
            "projection",
            glm::ortho(
            0.0f,1280.0f,
            0.0f,800.0f,
            -1.0f,1.0f
        )
        );

        shader.setMat4(
            "view",glm::mat4(1)
        );

        shader.setInt("beachAtmosphere",false);
        shader.setInt("beachSky",false);
        shader.setInt("beachWater",false);
        shader.setInt("animatedCharacter",false);
        shader.setInt("clockDisplay",false);
        shader.setInt("blastPanel",false);
        shader.setInt("radioBody",false);
        shader.setInt("smokeEffect",false);
        shader.setInt("flareEffect",false);
        shader.setInt("swanGhost",false);
        shader.setInt("beachGhost",false);
        shader.setInt("swanParticleType",0);
        shader.setInt("hasTexture",false);
        shader.setInt("unlit",true);


        shader.setFloat("menuTime",menuNow);
        shader.setInt("menuBackground",true);

        menuRect(
            640,400,1280,800,
            glm::vec3(1)
        );

        shader.setInt("menuBackground",false);
}

void Game::menuRect(float x,float y,float w,float h,glm::vec3 color) {
        shader.setInt("unlit",true);

        drawBox(
            {x,y,0},
            {w,h,.02f},
            color,false
        );
}

void Game::menuText(const std::string& message,float x,float y,float scale,glm::vec3 color) {
        shader.setInt("unlit",true);
        shader.setInt("hasTexture",false);

        drawLabel(
            shader,message,
            textAt(x,y,0,scale),
            color
        );
}
