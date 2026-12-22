#include "game.h"

void Game::drawSuitcaseContents(float time) {

    {
        glm::mat4 caseFrame=glm::rotate(
            glm::translate(
            glm::mat4(1),glm::vec3(10,0,2)
        ),
            glm::radians(20.0f),
            glm::vec3(0,1,0)
        );

        auto casePose=[&](float x,float y,float z) {
            return glm::translate(
                caseFrame,glm::vec3(x,y,z)
            );
        };


        glm::mat4 passport=casePose(
            -.22f,.047f,-.115f
        );

        passport=glm::rotate(
            passport,glm::radians(-8.0f),
            glm::vec3(0,1,0)
        );

        drawEvidence(
            3,passport,{.125f,.014f,.175f}
        );


        drawEvidence(
            2,casePose(.12f,.035f,-.07f),
            {.24f,.006f,.31f}
        );


        for(int cuff=0;cuff<2;cuff++) {
            glm::mat4 cuffPose=casePose(
                -.25f+cuff*.115f,
                .048f,
                .10f+cuff*.07f
            );

            for(int segment=0;segment<24;segment++) {
                float a=segment*6.2831853f/24;

                glm::mat4 segmentPose=glm::translate(
                    cuffPose,
                    glm::vec3(
                    .048f*std::cos(a),0,
                    .048f*std::sin(a)
                )
                );

                segmentPose=glm::rotate(
                    segmentPose,-a,
                    glm::vec3(0,1,0)
                );

                shader.setMat4("model",glm::scale(
                    segmentPose,
                    glm::vec3(.011f,.014f,.016f)
                ));

                shader.setInt("hasTexture",false);
                shader.setVec3(
                    "baseColor",
                    glm::vec3(.44f,.46f,.47f)
                );

                box.Draw(shader);
            }
        }


        for(int link=0;link<4;link++) {
            glm::mat4 linkPose=casePose(
                -.208f+link*.022f,
                .052f,
                .125f+link*.008f
            );

            shader.setMat4("model",glm::scale(
                linkPose,glm::vec3(.023f,.012f,.012f)
            ));

            shader.setInt("hasTexture",false);
            shader.setVec3(
                "baseColor",glm::vec3(.38f,.40f,.41f)
            );

            box.Draw(shader);
        }


        float slide=0,opening=0,pageTurn=0;

        if(beachInteraction==2) {
            slide=smoothProgress((time-1.8f)/1.0f);
            opening=smoothProgress((time-2.8f)/1.1f);
            pageTurn=smoothProgress((time-4.5f)/1.0f);

            if(time>6.2f)
                pageTurn*=1-smoothProgress((time-6.2f)/.8f);

            if(time>7.0f)
                opening*=1-smoothProgress((time-7.0f)/.8f);

            if(time>7.8f)
                slide*=1-smoothProgress((time-7.8f)/.7f);
        }

        glm::mat4 folderPose=casePose(
            .125f,
            .050f+.105f*slide,
            -.085f+.13f*slide
        );


        folderPose=glm::rotate(
            folderPose,
            glm::radians(24.0f)*slide,
            glm::vec3(1,0,0)
        );


        drawEvidence(
            0,folderPose,{.245f,.008f,.325f}
        );


        drawEvidence(
            2,glm::translate(
            folderPose,glm::vec3(0,.009f,0)
        ),
            {.225f,.003f,.300f}
        );


        glm::mat4 pagePose=glm::translate(
            folderPose,glm::vec3(-.115f,.014f,0)
        );

        pagePose=glm::rotate(
            pagePose,
            glm::radians(165.0f)*pageTurn,
            glm::vec3(0,0,1)
        );

        pagePose=glm::translate(
            pagePose,glm::vec3(.115f,0,0)
        );

        drawEvidence(
            1,pagePose,{.225f,.003f,.300f}
        );


        glm::mat4 coverPose=glm::translate(
            folderPose,glm::vec3(-.1225f,.022f,0)
        );

        coverPose=glm::rotate(
            coverPose,
            glm::radians(165.0f)*opening,
            glm::vec3(0,0,1)
        );

        coverPose=glm::translate(
            coverPose,glm::vec3(.1225f,0,0)
        );

        drawEvidence(
            0,coverPose,{.245f,.008f,.325f}
        );

        shader.setInt("hasTexture",false);
        shader.setInt("unlit",false);
    }
}
