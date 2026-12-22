#include "game.h"

void Game::drawLivingQuarters() {
    bunkBed.draw(shader,glm::scale(glm::translate(glm::mat4(1),{-7.6f,.90f,2.3f}),
        glm::vec3(1.80f/bunkBed.size.y)));
    drawBox({-5.6f,.72f,-1.7f},{1.6f,.12f,.9f},{.34f,.29f,.20f},false);
    drawBox({-6.25f,.35f,-1.7f},{.10f,.70f,.75f},{.2f,.22f,.21f},false);
    drawBox({-4.95f,.35f,-1.7f},{.10f,.70f,.75f},{.2f,.22f,.21f},false);
    tapeRecorder.draw(shader,glm::scale(glm::translate(glm::mat4(1),{-5.6f,1.03f,-1.9f}),
        glm::vec3(.50f/tapeRecorder.size.y)));



    {
        shader.setInt("unlit",false);
        shader.setInt("hasTexture",false);
        shader.setInt("architecturalSurface",false);


        drawDeskDecor();
        drawBedStorage();
        drawIndustrialDecor();
        shader.setInt("hasTexture",false);
        shader.setInt("unlit",false);
        shader.setInt("architecturalSurface",false);
    }

    drawLabel(shader,"LIVING QUARTERS",textAt(-8.5f,2.9f,-2.34f,.025f),{.88f,.82f,.65f});
}

void Game::drawBedStorage() {



        for(int storage=0;storage<3;storage++) {
            float x=-8.15f+storage*.50f;

            swanDetail(
                {x,.12f,2.35f},
                {.40f,.24f,.50f},
                {
                    .25f+storage*.045f,
                    .29f,
                    .24f
            }
            );

            swanDetail(
                {x,.249f,2.35f},
                {.42f,.025f,.52f},
                {.36f,.37f,.30f}
            );


            swanDetail(
                {x,.15f,2.09f},
                {.14f,.045f,.018f},
                {.12f,.14f,.12f}
            );
        }


        for(int shoe=0;shoe<2;shoe++) {
            float x=-7.95f+shoe*.19f;

            swanDetail(
                {x,.06f,1.69f},
                {.14f,.12f,.30f},
                {.19f,.18f,.15f},
                shoe*.12f
            );

            swanDetail(
                {x,.015f,1.69f},
                {.15f,.03f,.31f},
                {.09f,.10f,.09f},
                shoe*.12f
            );
        }

}
