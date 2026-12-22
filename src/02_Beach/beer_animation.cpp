#include "game.h"

void Game::drawBeerAnimation(float time,glm::mat4 crateFrame) {
    auto supplyPose=[&](float x,float y,float z) {
        return glm::translate(
            crateFrame,glm::vec3(x,y,z)
        );
    };

    float roll=0,stand=0,raise=0,tab=0;

    if(beachInteraction==0) {
        roll=smoothProgress((time-1.8f)/.9f);
        stand=smoothProgress((time-2.7f)/.7f);
        raise=smoothProgress((time-3.1f)/.6f);
        tab=smoothProgress((time-3.9f)/.25f);

        if(time>5.2f) {
            float reset=smoothProgress(
                (time-5.2f)/1.1f
            );

            roll*=1-reset;
            stand*=1-reset;
            raise*=1-reset;
            tab*=1-reset;
        }
    }

    glm::mat4 beerPose=supplyPose(
        -.33f+.40f*roll,
        .18f+.115f*stand+.31f*raise,
        .09f+.12f*stand
    );


    beerPose=glm::rotate(
        beerPose,
        glm::radians(90.0f*(1-stand)),
        glm::vec3(1,0,0)
    );

    beerPose=glm::rotate(
        beerPose,
        roll*5.71f*(1-stand),
        glm::vec3(0,1,0)
    );

    drawSupplyCan(
        6,beerPose,.14f,.34f
    );


    if(tab>.05f) {
        glm::mat4 opening=glm::translate(
            beerPose,glm::vec3(0,.177f,-.023f)
        );

        shader.setMat4("model",glm::scale(
            opening,
            glm::vec3(.043f,.003f,.035f)
        ));

        shader.setInt("hasTexture",false);
        shader.setVec3(
            "baseColor",glm::vec3(.018f)
        );

        box.Draw(shader);
    }


    glm::mat4 tabPose=glm::translate(
        beerPose,glm::vec3(0,.183f,.018f)
    );

    tabPose=glm::rotate(
        tabPose,glm::radians(65.0f)*tab,
        glm::vec3(1,0,0)
    );

    shader.setMat4("model",glm::scale(
        tabPose,glm::vec3(.035f,.008f,.048f)
    ));

    shader.setInt("hasTexture",false);
    shader.setVec3(
        "baseColor",glm::vec3(.48f,.49f,.46f)
    );

    box.Draw(shader);


    if(beachInteraction==0 &&
        time>=4.15f && time<5.2f) {
        for(int i=0;i<24;i++) {
            float age=time-4.15f-i*.022f;

            if(age<0 || age>.55f) continue;

            float a=i*2.39996f;

            glm::vec3 local(
                std::cos(a)*age*.20f,
                .18f+age*.72f-age*age*.95f,
                -.023f+std::sin(a)*age*.20f
            );

            glm::vec3 foamPoint=glm::vec3(
                beerPose*glm::vec4(local,1)
            );

            float bubble=.009f*(1-age);

            shader.setInt("hasTexture",false);
            shader.setVec3(
                "baseColor",
                glm::vec3(.85f,.82f,.68f)
            );

            shader.setMat4("model",glm::scale(
                glm::translate(glm::mat4(1),foamPoint),
                glm::vec3(bubble)
            ));

            alarmBulb.Draw(shader);
        }
    }

    shader.setInt("hasTexture",false);

}
