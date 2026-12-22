#include "game.h"
#include "game_audio.h"

void Game::drawBeachHorror(float cinematicTime,bool monsterWindow,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up) {

    bool showGhost=horrorActive && (
        (cinematicTime>=5.0f &&
        cinematicTime<10.0f) ||
        (cinematicTime>=23.0f &&
        cinematicTime<28.0f)
    );

    if(showGhost) {
        auto drawApparition=[&](glm::vec3 position) {
            position.y=0;

            glm::vec3 direction=playerPos-position;

            float facing=std::atan2(
                direction.x,
                direction.z
            );

            shader.setInt("beachGhost",true);

            jack.draw(shader,position,facing);

            shader.setInt("beachGhost",false);
        };

        float savedWalkTime=jack.walkTime;

        jack.walkTime=.6f;

        drawApparition(ghostPosition);

        if(ghostStage==2)
            drawApparition(secondGhostPosition);

        jack.walkTime=savedWalkTime;

        shader.setInt("animatedCharacter",false);
        shader.setInt("hasTexture",false);
    }


    if(horrorActive &&
        monsterSpawned &&
        monsterWindow) {
        float monsterAge=cinematicTime-
        (cinematicTime>=29.0f?29.0f:11.0f);

        float formation=smoothProgress(
            monsterAge/1.8f
        );

        float dissolution=1.0f-smoothProgress(
            (monsterAge-8.0f)/3.0f
        );

        float presence=
        formation*dissolution;

        struct HorrorPuff {
            glm::vec3 position;
            float scale;
        };

        std::vector<HorrorPuff> smoke;

        smoke.reserve(180);

        for(int puff=0;puff<180;puff++) {
            float phase=puff*2.39996f;
            float layer=float(puff%30)/29.0f;

            float height=
            .35f+layer*4.8f;

            float radius=
            (.45f+
                std::sin(layer*3.14159f)*1.3f)
            *(.55f+.45f*formation);

            float rotation=
            phase+
            cinematicTime*(.6f+layer*.8f);

            float curlX=
            std::sin(
                layer*5.0f+
                cinematicTime*.85f
            )*.70f;

            float curlZ=
            std::cos(
                layer*5.0f-
                cinematicTime*.70f
            )*.55f;

            glm::vec3 position=
            monsterPosition+
            glm::vec3(
                std::sin(rotation)*radius+
                curlX,

                height+
                std::sin(
                phase+cinematicTime
            )*.24f,

                std::cos(rotation)*radius+
                curlZ
            );

            float size=
            (1.0f+(puff%7)*.19f)*
            (.55f+.45f*formation);

            smoke.push_back({
                    position,size
            });
        }

        std::sort(
            smoke.begin(),smoke.end(),
            [&](const HorrorPuff& a,
            const HorrorPuff& b) {
                return glm::distance(
                a.position,cameraPos
            )>
                glm::distance(
                b.position,cameraPos
            );
        }
        );

        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        glDepthMask(GL_FALSE);

        shader.setInt("smokeEffect",true);

        shader.setFloat(
            "smokeTime",
            cinematicTime
        );

        shader.setFloat(
            "smokeOpacity",
            presence*.43f
        );

        glm::mat4 facing=glm::inverse(
            glm::lookAt(
            cameraPos,target,up
        )
        );

        facing[3]=glm::vec4(0,0,0,1);

        for(const HorrorPuff& puff:smoke) {
            glm::mat4 pose=
            glm::translate(
                glm::mat4(1),
                puff.position
            )*facing;

            pose=glm::scale(
                pose,glm::vec3(puff.scale)
            );

            smokeQuad.draw(shader,pose);
        }

        shader.setInt("smokeEffect",false);

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
}

