#include "game.h"

// Distance and dot-product angle tests restrict interactions to nearby objects.
bool canInteract(glm::vec3 playerPos,glm::vec3 direction,glm::vec3 target,float maxDistance,float maxAngle) {
    glm::vec3 offset=target-playerPos;
    float distance=glm::length(offset);
    return distance>0.001f && distance<=maxDistance &&
    glm::dot(glm::normalize(offset),direction)>=std::cos(glm::radians(maxAngle));
}
bool correctNumbers(const std::string& input) {
    return input=="4 8 15 16 23 42";
}

void Game::drawEvidence(
    int texture,glm::mat4 pose,glm::vec3 size
) {
    evidencePackage.textures[0].id=
    evidenceTextures[texture];

    shader.setMat4("model",glm::scale(pose,size));
    shader.setVec3("baseColor",glm::vec3(.72f));
    shader.setInt("hasTexture",true);
    shader.setInt("architecturalSurface",false);
    evidencePackage.Draw(shader);
    shader.setInt("hasTexture",false);
}

void Game::drawSupplyCan(
    int label,glm::mat4 pose,
    float diameter,float height
) {
    glm::mat4 model=glm::scale(
        pose,glm::vec3(diameter,height,diameter)
    );

    shader.setMat4("model",model);
    shader.setVec3("baseColor",glm::vec3(1));
    shader.setInt("hasTexture",true);
    shader.setInt("architecturalSurface",false);
    shader.setVec3("baseColor",glm::vec3(.62f)); supplyCans[label]->Draw(shader);

    shader.setMat4("model",model);
    shader.setInt("hasTexture",false);
    shader.setVec3(
        "baseColor",glm::vec3(.32f,.34f,.33f)
    );
    supplyCaps.Draw(shader);


    for(int rim=0;rim<2;rim++) {
        glm::mat4 rimPose=glm::translate(
            pose,glm::vec3(
            0,(rim?.49f:-.49f)*height,0
        )
        );

        shader.setMat4("model",glm::scale(
            rimPose,
            glm::vec3(
            diameter*1.05f,.012f,diameter*1.05f
        )
        ));

        shader.setInt("hasTexture",false);
        supplyCaps.Draw(shader);
    }
}

void Game::medicalCylinder(
    glm::mat4 pose,float diameter,
    float height,glm::vec3 color
) {
    glm::mat4 model=glm::scale(
        pose,glm::vec3(diameter,height,diameter)
    );

    shader.setMat4("model",model);
    shader.setVec3("baseColor",color);
    shader.setInt("hasTexture",false);

    medicalBottles[0]->Draw(shader);
    supplyCaps.Draw(shader);
}

void Game::medicalBottle(
    int label,glm::mat4 pose,
    float diameter,float height
) {
    medicalCylinder(
        pose,diameter,height,
        {.40f,.24f,.095f}
    );

    shader.setMat4("model",glm::scale(
        pose,glm::vec3(
        diameter*1.015f,
        height*.65f,
        diameter*1.015f
    )
    ));

    shader.setVec3(
        "baseColor",glm::vec3(.85f)
    );

    shader.setInt("hasTexture",true);
    shader.setInt("architecturalSurface",false);

    medicalBottles[label]->Draw(shader);

    medicalCylinder(
        glm::translate(
        pose,glm::vec3(0,height*.53f,0)
    ),
        diameter*.70f,.014f,
        {.63f,.66f,.63f}
    );
}

void Game::tickCountdown(double elapsed) {
    timeLeft=std::max(0.0,timeLeft-elapsed);
    if(timeLeft<=0) {
        if(clockFailureTime<0) {
            clockFailureTime=0;
            horrorActive=true;
            horrorTime=0;
        }
        else clockFailureTime+=elapsed;
    } else clockFailureTime=-1;
}
