#include "game.h"

bool beachCanWalkTo(glm::vec3 position) {
    if(!planeCanWalkTo(position)) return false;
    const float playerRadius=.28f;
    if(position.x < -22 || position.x > 22 || position.z < -15.5f || position.z > 76.0f) return false;

    const glm::vec4 obstacles[]={
        {6.2f,7.8f,1.62f,2.38f},
        {2.35f,3.65f,.40f,1.60f}, {9.55f,10.45f,1.65f,2.35f}
    };
    for(const glm::vec4& bounds:obstacles) {
        if(position.x>bounds.x-playerRadius && position.x<bounds.y+playerRadius &&
            position.z>bounds.z-playerRadius && position.z<bounds.w+playerRadius) return false;
    }


    auto solidBox=[&](
        float x,float z,
        float width,float depth
    ) {
        return
        std::abs(position.x-x)<
        width*.5f+playerRadius &&
        std::abs(position.z-z)<
        depth*.5f+playerRadius;
    };


    for(int crate=0;crate<5;crate++) {
        float x=17.5f+(crate%2)*.80f;
        float z=3.0f+(crate/2)*.85f;

        if(solidBox(x,z,.62f,.52f))
            return false;
    }


    for(int seat=0;seat<3;seat++) {
        float angle=glm::radians(
            35.0f+seat*120.0f
        );

        float x=1.0f+
        std::cos(angle)*1.75f;

        float z=5.0f+
        std::sin(angle)*1.75f;

        if(solidBox(x,z,.73f,.37f))
            return false;
    }


    if(glm::length(glm::vec2(
        position.x-1.0f,
        position.z-5.0f
    ))<.60f+playerRadius)
    return false;


    if(solidBox(17.73f,5.525f,.61f,.40f))
        return false;


    if(solidBox(19.0f,6.0f,.75f,.46f))
        return false;


    for(int bed=0;bed<2;bed++) {
        float x=bed==0?-.95f:.95f;

        if(solidBox(5.0f-x,6.0f,.82f,1.80f))
            return false;

        if(solidBox(5.0f-x,4.95f,.43f,.35f))
            return false;
    }


    if(solidBox(13.0f,6.72f,3.35f,.49f))
        return false;


    if(solidBox(14.65f,5.64f,.65f,.48f))
        return false;


    for(int container=0;container<3;container++) {
        float z=-.05f+container*.40f;

        if(solidBox(11.25f,6.0f-z,.37f,.32f))
            return false;
    }


    if(solidBox(15.0f,-1.48f,1.75f,.40f))
        return false;


    if(solidBox(14.0f,-2.25f,.52f,.48f))
        return false;


    for(int rock=0;rock<24;rock++) {
        float seed=rock*2.39996f;

        float x=(rock%2==0?-1:1)*
        (8.5f+(rock%8)*1.7f);

        float z=12.0f+
        (rock/8)*11.0f+
        std::sin(seed)*2.8f;

        float size=.18f+(rock%5)*.12f;

        if(size>=.42f) {
            if(glm::length(glm::vec2(
                position.x-x,
                position.z-z
            ))<size*.50f+playerRadius)
            return false;
        }
    }


    for(int branch=0;branch<9;branch++) {
        float seed=branch*2.39996f;

        float x=(branch%2==0?-1:1)*
        (12.0f+(branch%4)*2.0f);

        float z=14.0f+branch*3.5f;

        float dx=position.x-x;
        float dz=position.z-z;

        float localX=
        std::cos(seed)*dx-
        std::sin(seed)*dz;

        float localZ=
        std::sin(seed)*dx+
        std::cos(seed)*dz;

        float length=
        1.5f+(branch%3)*.45f;

        if(std::abs(localX)<length*.5f+playerRadius &&
            std::abs(localZ)<.08f+playerRadius)
        return false;
    }


    const glm::vec3 shelters[]={{5,6,180},{13,6,180},{15,-2,180}};
    const glm::vec2 halfSize[]={{2.0f,1.30f},{2.5f,1.15f},{1.45f,1.05f}};
    for(int index=0;index<3;index++) {
        float angle=glm::radians(shelters[index].z);
        float dx=position.x-shelters[index].x,dz=position.z-shelters[index].y;
        float x=std::cos(angle)*dx-std::sin(angle)*dz;
        float z=std::sin(angle)*dx+std::cos(angle)*dz;
        if(std::abs(x)<halfSize[index].x+.28f && std::abs(z+halfSize[index].y)<.30f) return false;
        if(index!=1 && std::abs(x-halfSize[index].x)<.30f && std::abs(z)<halfSize[index].y+.28f) return false;
        if(index==0 && std::abs(x+halfSize[index].x)<.30f && std::abs(z)<halfSize[index].y+.28f) return false;
    }
    return true;
}
