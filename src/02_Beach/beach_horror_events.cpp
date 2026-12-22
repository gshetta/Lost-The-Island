#include "game.h"
#include "game_audio.h"
void Game::tickBeachHorror(float deltaTime) {
    if(horrorToggleRequested) {horrorActive=!horrorActive;horrorTime=0;horrorToggleRequested=false;}
    if(horrorActive) {horrorTime+=deltaTime;beachHorrorAmount=std::min(1.0f,beachHorrorAmount+deltaTime*.7f);}
    else beachHorrorAmount=std::max(0.0f,beachHorrorAmount-deltaTime);
}
void Game::updateBeachHorror(float deltaTime,float& cinematicTime,bool& monsterWindow) {

    if(!horrorActive ||
        horrorTime<previousBeachHorrorTime) {
        ghostStage=0;
        monsterSpawned=false;
    }
    previousBeachHorrorTime=
    horrorActive?horrorTime:-1;
    cinematicTime=std::fmod(
        float(horrorTime),40.0f
    );
    int activeCycle=int(horrorTime/40.0);
    if(!horrorActive ||
        horrorCycle!=activeCycle) {
        ghostStage=0;
        monsterSpawned=false;
        horrorCycle=activeCycle;
    }


    auto lightningPulse=[&](float moment) {
        float age=cinematicTime-moment;
        if(age<0 || age>.65f)
            return 0.0f;
        return std::exp(-age*7.0f);
    };
    float lightning=0;
    if(horrorActive) {
        lightning=std::max(
            lightningPulse(1.0f),
            lightningPulse(27.0f)
        );
    }
    shader.setFloat(
        "beachLightning",
        lightning
    );
    shader.setInt("beachGhost",false);


    auto horrorSpawn=[&](
        float distance,float angle
    ) {
        glm::vec3 direction=
        lookDirection(yaw,0);
        for(int attempt=0;attempt<8;attempt++) {
            float rotation=
            glm::radians(
                angle+attempt*45.0f
            );
            glm::vec3 offset=
            glm::vec3(
                glm::rotate(
                glm::mat4(1),
                rotation,
                glm::vec3(0,1,0)
            )*
                glm::vec4(direction,0)
            );
            glm::vec3 candidate=
            playerPos+offset*distance;
            candidate.x=std::clamp(
                candidate.x,-20.0f,20.0f
            );
            candidate.z=std::clamp(
                candidate.z,-13.0f,73.0f
            );
            candidate.y=1.0f;
            glm::vec3 separation=
            candidate-playerPos;
            separation.y=0;
            if(glm::length(separation)>4.0f &&
                beachCanWalkTo(candidate)) {
                return candidate;
            }
        }
        return glm::vec3(
            std::clamp(
            playerPos.x+6.0f,-20.0f,20.0f
        ),
            1.0f,
            std::clamp(
            playerPos.z+6.0f,-13.0f,73.0f
        )
        );
    };

    float encounterAngle=
    float(activeCycle)*137.5f;

    if(horrorActive &&
        cinematicTime>=5.0f &&
        cinematicTime<10.0f &&
        ghostStage==0) {
        ghostPosition=horrorSpawn(
            8.0f,
            -18.0f+encounterAngle
        );
        ghostStage=1;
    }

    if(horrorActive &&
        cinematicTime>=11.0f &&
        cinematicTime<22.0f &&
        !monsterSpawned) {
        monsterPosition=horrorSpawn(
            14.0f,
            35.0f+encounterAngle
        );
        monsterPosition.y=0;
        monsterSpawned=true;
    }

    if(cinematicTime>=22.0f &&
        cinematicTime<29.0f) {
        monsterSpawned=false;
    }
    if(horrorActive &&
        cinematicTime>=23.0f &&
        cinematicTime<28.0f &&
        ghostStage<2) {
        ghostPosition=horrorSpawn(
            7.0f,
            -35.0f+encounterAngle
        );
        secondGhostPosition=horrorSpawn(
            10.0f,
            40.0f+encounterAngle
        );
        ghostStage=2;
    }

    if(horrorActive &&
        cinematicTime>=29.0f &&
        !monsterSpawned) {
        monsterPosition=horrorSpawn(
            14.0f,
            -65.0f+encounterAngle
        );
        monsterPosition.y=0;
        monsterSpawned=true;
    }
    monsterWindow=
    (cinematicTime>=11.0f &&
        cinematicTime<22.0f) ||
    cinematicTime>=29.0f;
    if(horrorActive &&
        monsterSpawned &&
        monsterWindow) {
        glm::vec3 direction=
        playerPos-monsterPosition;
        direction.y=0;
        float distance=glm::length(direction);
        if(distance>4.5f) {
            float speed=2.0f;
            float movement=std::min(
                speed*deltaTime,
                distance-4.5f
            );
            monsterPosition+=
            direction/distance*movement;
        }
    }
}
