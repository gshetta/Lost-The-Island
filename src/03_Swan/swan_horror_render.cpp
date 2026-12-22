#include "game.h"

void Game::drawSwanHorror(double now,bool swanApparition,bool objectsFlying,float electromagneticPulse,glm::vec3 cameraPos,glm::vec3 renderTarget,glm::vec3 renderUp) {


    int apparitionCycle=int(horrorTime/40.0);

    if(!horrorActive ||
        apparitionCycle!=swanGhostCycle) {
        swanGhostCycle=apparitionCycle;
        swanGhostPlaced=false;
    }

    if(swanApparition && !swanGhostPlaced) {
        glm::vec3 candidates[]={
            {-2.0f,playerPos.y,2.8f},
            {2.5f,playerPos.y,1.8f},
            {-6.0f,playerPos.y,1.0f},
            {-7.5f,playerPos.y,2.0f},
            {.5f,playerPos.y,3.1f}
        };

        float bestScore=-1000.0f;

        glm::vec3 forward=
        lookDirection(yaw,0);

        for(int i=0;i<5;i++) {
            int index=(i+apparitionCycle)%5;

            glm::vec3 candidate=candidates[index];
            glm::vec3 difference=candidate-playerPos;

            difference.y=0;

            float distance=glm::length(difference);

            if(distance<1.7f || distance>8)
                continue;

            if(!canWalkTo(
                candidate,candidate,blastDoorProgress
            )) continue;

            float score=
            glm::dot(difference/distance,forward)*3-
            std::abs(distance-4.0f)*.20f;

            if((candidate.x<-4)==(playerPos.x<-4))
                score+=2;

            if(score>bestScore) {
                bestScore=score;
                swanGhostPosition=candidate;
                swanGhostPlaced=true;
            }
        }
    }

    if(swanApparition && swanGhostPlaced) {
        glm::vec3 position=swanGhostPosition;
        position.y=0;

        glm::vec3 direction=playerPos-position;

        float facing=std::atan2(
            direction.x,direction.z
        );

        float savedWalkTime=jack.walkTime;
        jack.walkTime=.6f;

        shader.setInt("swanGhost",true);

        jack.draw(shader,position,facing);

        shader.setInt("swanGhost",false);
        shader.setInt("animatedCharacter",false);
        shader.setInt("hasTexture",false);

        jack.walkTime=savedWalkTime;
    }


    if(flyingAmount>0) {
        std::vector<glm::vec3> smokePositions;
        for(int puff=0;puff<54;puff++) {
            float phase=puff*2.39996f;
            float radius=.25f+(puff%7)*.12f;
            smokePositions.push_back(glm::vec3(1.4f+std::sin(phase+flyingTime*.8f)*radius,
                .3f+(puff%11)*.23f,4.17f+std::cos(phase+flyingTime*.7f)*.22f));
        }
        std::sort(smokePositions.begin(),smokePositions.end(),[&](glm::vec3 a,glm::vec3 b) {
                return glm::dot(a-cameraPos,a-cameraPos)>glm::dot(b-cameraPos,b-cameraPos);
        });
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        shader.setInt("smokeEffect",true);
        shader.setFloat("smokeTime",flyingTime);
        shader.setFloat("smokeOpacity",flyingAmount*.35f);
        glm::mat4 facing=glm::inverse(glm::lookAt(cameraPos,renderTarget,renderUp));
        facing[3]=glm::vec4(0,0,0,1);
        for(glm::vec3 position:smokePositions) {
            glm::mat4 pose=glm::translate(glm::mat4(1),position)*facing;
            smokeQuad.draw(shader,glm::scale(pose,glm::vec3(.35f)));
        }
        shader.setInt("smokeEffect",false);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }

    drawSwanParticles(now,objectsFlying,electromagneticPulse,cameraPos,renderTarget,renderUp);
}
