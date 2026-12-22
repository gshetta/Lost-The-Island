#include "game.h"
#include "game_audio.h"

void Game::tickSwanHorror(double elapsed) {
    if(horrorToggleRequested) {
        horrorActive=!horrorActive;
        horrorTime=0;
        horrorToggleRequested=false;
    }
    if(horrorActive) {
        horrorTime+=elapsed;
        if(horrorTime>1.5)
            blastDoorProgress=std::min(1.0f,blastDoorProgress+float(elapsed)/2.8f);
    } else {
        blastDoorProgress=std::max(0.0f,blastDoorProgress-float(elapsed)/2.8f);
    }
    if(4.0f*(1.0f-blastDoorProgress)<1.9f && std::abs(playerPos.x+4.0f)<.30f) {
        if(playerPos.x>=-4.0f) playerPos.x=-3.69f;
        else playerPos.x=-4.31f;
    }
}

Game::SwanEffects Game::updateSwanEffects(double now,double elapsed,float deltaTime) {

    float swanPhase=std::fmod(
        float(horrorTime),40.0f
    );

    bool firstSurge=
    swanPhase>=5.0f && swanPhase<15.0f;

    bool secondSurge=
    swanPhase>=27.0f && swanPhase<37.0f;

    bool swanBlackout=
    horrorActive &&
    swanPhase>=15.0f && swanPhase<20.0f;

    bool swanApparition=
    horrorActive &&
    swanPhase>=20.0f && swanPhase<27.0f;

    float electromagneticPulse=0;

    if(horrorActive && firstSurge) {
        electromagneticPulse=
        smoothProgress((swanPhase-5.0f)/2.0f)*
        (1.0f-smoothProgress(
            (swanPhase-13.0f)/2.0f
        ));
    }

    if(horrorActive && secondSurge) {
        electromagneticPulse=
        smoothProgress((swanPhase-27.0f)/2.0f)*
        (1.0f-smoothProgress(
            (swanPhase-35.0f)/2.0f
        ));
    }


    if(horrorActive) {
        electromagneticPulse=
        .60f+.40f*electromagneticPulse;
    }

    bool objectsFlying=horrorActive;

    bool supernaturalRecord=
    horrorActive && horrorTime>1.5;
    if(objectsFlying) {
        flyingAmount=std::min(1.0f,flyingAmount+float(elapsed)*.65f);
        flyingTime+=float(elapsed);
    } else {
        flyingAmount=std::max(0.0f,flyingAmount-float(elapsed)*1.2f);
        if(flyingAmount==0) flyingTime=0;
    }
    if(supernaturalRecord) { horrorLidOpening=std::min(1.0f,horrorLidOpening+deltaTime);
        if(horrorLidOpening>=1.0f)
            horrorArmMovement=std::min(1.0f,horrorArmMovement+deltaTime/ .6f);
    } else {
        horrorArmMovement=std::max(0.0f,horrorArmMovement-deltaTime/ .6f);
        if(horrorArmMovement==0)
            horrorLidOpening=std::max(0.0f,horrorLidOpening-deltaTime);
    }
    if(horrorArmMovement>.95f)
        horrorRecordAngle=std::fmod(horrorRecordAngle+deltaTime*3.5f,glm::radians(360.0f));
    float visibleCupboardAngle=cupboardAngle;
    if(!cupboardInteracting && flyingAmount>0) {
        float rattle=12.0f+std::sin(flyingTime*13.0f)*7.0f
        +std::sin(flyingTime*21.0f)*3.0f;
        visibleCupboardAngle=glm::radians(rattle)*flyingAmount;
    }
    float visibleLidAngle=lidAngle;
    float visibleTonearmAngle=tonearmAngle;
    float visibleRecordAngle=recordAngle;
    if(!recordInteracting && !recordOpen) {
        visibleLidAngle=-glm::radians(70.0f)*horrorLidOpening;
        visibleTonearmAngle=-glm::radians(24.0f)*horrorArmMovement;
        visibleRecordAngle=horrorRecordAngle;
    }
    if(objectsFlying && !debrisWasActive) {
        for(LooseObject& object:looseObjects)
            object.gustTimer=debrisRandom(debrisRandomizer)*1.8f;
    }
    debrisWasActive=objectsFlying;
    for(size_t index=0;index<looseObjects.size();index++) {
        LooseObject& object=looseObjects[index];
        bool paper=index<18;
        float floorHeight=.045f;
        if(!paper) floorHeight=.065f;
        if(objectsFlying) {
            object.gustTimer-=deltaTime;
            if(object.gustTimer<=0) {
                object.disturbed=true;
                object.velocity.x=(debrisRandom(debrisRandomizer)*2-1)*1.8f;
                object.velocity.z=(debrisRandom(debrisRandomizer)*2-1)*1.8f;
                if(!paper && object.position.z>3.8f) object.velocity.z=-2.0f;
                object.velocity.y=
                1.5f+
                debrisRandom(debrisRandomizer)*
                (secondSurge?3.5f:2.5f);
                object.spin={debrisRandom(debrisRandomizer)*3-1.5f,
                    debrisRandom(debrisRandomizer)*3-1.5f,
                    debrisRandom(debrisRandomizer)*3-1.5f};
                object.gustTimer=.5f+debrisRandom(debrisRandomizer)*1.3f;
                if(!paper) object.gustTimer=2.0f+debrisRandom(debrisRandomizer)*2.0f;
            }
        }
        if(!object.disturbed) continue;
        float gravity=1.5f;
        if(objectsFlying) {
            gravity=paper?.65f:1.25f;
        } else {
            gravity=4.5f;
        }
        if(objectsFlying) {
            glm::vec3 magneticDirection=
            glm::vec3(1.4f,1.8f,4.0f)-
            object.position;

            float magneticDistance=
            glm::length(magneticDirection);

            if(magneticDistance>.25f) {
                object.velocity+=
                magneticDirection/magneticDistance*
                (secondSurge?3.2f:1.8f)*
                electromagneticPulse*deltaTime;
            }
        }

        object.velocity.y-=gravity*deltaTime;
        object.position+=object.velocity*deltaTime;
        object.rotation+=object.spin*deltaTime;
        float leftLimit=-.95f;
        if(!paper) leftLimit=-3.1f;
        if(object.position.x<leftLimit) { object.position.x=leftLimit; object.velocity.x=std::abs(object.velocity.x); }
        if(object.position.x>3.6f) { object.position.x=3.6f; object.velocity.x=-std::abs(object.velocity.x); }
        if(object.position.z<1.25f) { object.position.z=1.25f; object.velocity.z=std::abs(object.velocity.z); }
        if(object.position.z>4.25f) { object.position.z=4.25f; object.velocity.z=-std::abs(object.velocity.z); }
        if(object.position.y>2.95f) { object.position.y=2.95f; object.velocity.y=-.5f; }
        if(object.position.y<=floorHeight) {
            object.position.y=floorHeight;
            object.velocity=glm::vec3(0);
            object.spin=glm::vec3(0);
            object.rotation.x=0;
            object.rotation.z=0;
        }
    }
    gameAudio->swan(
        now,deltaTime,timeLeft,clockFailureTime,
        horrorActive,horrorTime,
        (horrorActive && horrorArmMovement>.95f) ||
        (recordInteracting && recordTime>=2.2 &&
        recordTime<6.2),
        glm::distance(playerPos,recordTarget),
        bunkerInteracting,bunkerTime,blastDoorProgress,resetDone
    );

    float horrorMotionTime=0;
    float horrorMotion=0;
    if(horrorActive && horrorTime>1.5) {
        horrorMotionTime=float(horrorTime-1.5);
        horrorMotion=.12f+
        electromagneticPulse*
        (secondSurge?1.65f:1.0f);
    }
    return {visibleCupboardAngle,visibleLidAngle,visibleTonearmAngle,visibleRecordAngle,
        swanBlackout,swanApparition,objectsFlying,electromagneticPulse,horrorMotionTime,horrorMotion};
}

