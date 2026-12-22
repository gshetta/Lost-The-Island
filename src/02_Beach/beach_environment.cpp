#include "game.h"

void Game::placeBeach(SceneAsset& asset,glm::vec3 feet,float extent,float angle) {
    float scale=extent/3.5f;
    glm::mat4 pose=glm::translate(glm::mat4(1),feet+glm::vec3(0,asset.size.y*scale*.5f,0));
    pose=glm::rotate(pose,angle,glm::vec3(0,1,0));
    if(&asset==&beachJungle) {
        float heightMultiplier=1.8f+
        1.2f*std::clamp(
            (feet.z-20.0f)/55.0f,
            0.0f,1.0f
        );

        pose[3].y=feet.y+
        asset.size.y*scale*
        heightMultiplier*.5f;

        asset.draw(shader,glm::scale(
            pose,
            glm::vec3(
            scale,
            scale*heightMultiplier,
            scale
        )
        ));
    } else {
        asset.draw(shader,glm::scale(
            pose,glm::vec3(scale)
        ));
    }
}

void Game::drawBeachEnvironment(double now,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up) {
    drawBeachGround(now);
    drawCampfire(now,cameraPos,target,up);
    drawJungle();
    drawWreckage();
    drawUndergrowth();
    drawShoreDetails();
    drawWildlife(now);
    drawSleepingTent();
    drawSupplyTent();
    drawRestingTent();
    drawCampSupplies();
}
