#include "game.h"
void Game::drawCrateContents(float time) {

    glm::mat4 crateFrame=glm::rotate(
        glm::translate(
        glm::mat4(1),glm::vec3(3,0,1)
    ),
        glm::radians(15.0f),
        glm::vec3(0,1,0)
    );
    auto supplyPose=[&](float x,float y,float z) {
        return glm::translate(
            crateFrame,glm::vec3(x,y,z)
        );
    };

    const glm::vec3 foodPositions[]={
        {-.36f,.25f,-.17f},
        {-.14f,.25f,-.17f},
        {-.36f,.24f,.035f},
        {-.14f,.24f,.035f}
    };
    for(int i=0;i<4;i++) {
        glm::mat4 pose=supplyPose(
            foodPositions[i].x,
            foodPositions[i].y,
            foodPositions[i].z
        );
        pose=glm::rotate(
            pose,glm::radians(float(i-1)*8.0f),
            glm::vec3(0,1,0)
        );
        drawSupplyCan(i,pose,.19f,.30f);
    }

    drawSupplyCan(
        6,supplyPose(.09f,.29f,-.17f),
        .14f,.37f
    );

    for(int i=0;i<2;i++) {
        glm::mat4 pose=supplyPose(
            .24f+i*.19f,
            .29f,
            -.13f
        );
        supplyPackage.textures[0].id=
        supplyTextures[7+i];
        shader.setMat4("model",glm::scale(
            pose,glm::vec3(.17f,.37f,.17f)
        ));
        shader.setVec3(
            "baseColor",
            glm::vec3(.65f)
        );
        shader.setInt("hasTexture",true);
        shader.setInt("architecturalSurface",false);
        supplyPackage.Draw(shader);
    }

    for(int i=0;i<3;i++) {
        glm::mat4 pose=supplyPose(
            .35f,.10f+i*.022f,.15f
        );
        pose=glm::rotate(
            pose,.08f*float(i),
            glm::vec3(0,1,0)
        );
        shader.setMat4("model",glm::scale(
            pose,glm::vec3(.24f,.020f,.19f)
        ));
        shader.setInt("hasTexture",false);
        shader.setVec3(
            "baseColor",
            i==2?glm::vec3(.40f,.12f,.08f):
            glm::vec3(.55f,.48f,.34f)
        );
        box.Draw(shader);
    }
    drawBeerAnimation(time,crateFrame);
}
