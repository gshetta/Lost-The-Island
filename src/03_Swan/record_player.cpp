#include "game.h"

void Game::drawRecordPlayer(float visibleLidAngle,float visibleTonearmAngle,float visibleRecordAngle) {
    drawBox({-8.0f,.72f,-1.7f},{1.5f,.12f,.9f},{.34f,.29f,.20f},false);
    drawBox({-8.6f,.35f,-1.7f},{.10f,.70f,.75f},{.2f,.22f,.21f},false);
    drawBox({-7.4f,.35f,-1.7f},{.10f,.70f,.75f},{.2f,.22f,.21f},false);
    glm::mat4 recordPlacement=glm::scale(
        glm::translate(glm::mat4(1),{-8.0f,.78f+recordPlayer.size.y*(.55f/recordPlayer.size.x)*.5f,-1.7f}),glm::vec3(.55f/recordPlayer.size.x));
    for(size_t part=0;part<recordPlayer.meshes.size();part++) {
        std::string name=recordPlayer.meshNames[part];
        if(name=="album_sleeve") continue;
        glm::vec3 pivot(0);
        glm::vec3 axis(0,1,0);
        float angle=0;
        if(name=="Vinyl Lid" || name=="Clip Lock") {
            pivot=glm::vec3(32,10,-14);
            axis=glm::vec3(1,0,0);
            angle=visibleLidAngle;
        } else if(name=="record_arm") {
            pivot=glm::vec3(46.6123f,10.6506f,-7.91485f);
            angle=visibleTonearmAngle;
        } else if(name=="Vinyl.002") {
            pivot=glm::vec3(28,10,5);
            angle=visibleRecordAngle;
        }
        glm::mat4 partRotation=glm::translate(glm::mat4(1),pivot);
        partRotation=glm::rotate(partRotation,angle,axis);
        partRotation=glm::translate(partRotation,-pivot);
        shader.setMat4("model",recordPlacement*recordPlayer.model*partRotation);
        shader.setVec3("baseColor",glm::vec3(1));
        shader.setInt("hasTexture",true);
        recordPlayer.meshes[part]->Draw(shader);
    }
}
