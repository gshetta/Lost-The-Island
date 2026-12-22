#include "game.h"

void Game::drawDeskDecor() {



        swanDetail(
            {-1.62f,.801f,-1.80f},
            {.23f,.042f,.30f},
            {.24f,.30f,.23f},
            .15f
        );


        swanDetail(
            {-1.62f,.805f,-1.80f},
            {.218f,.022f,.286f},
            {.78f,.75f,.64f},
            .15f
        );

        swanDetail(
            {-1.62f,.825f,-1.80f},
            {.23f,.012f,.30f},
            {.27f,.33f,.25f},
            .15f
        );


        swanDetail(
            {-1.62f,.834f,-1.80f},
            {.13f,.004f,.08f},
            {.78f,.76f,.64f},
            .15f
        );


        for(int pencil=0;pencil<2;pencil++) {
            float x=-1.48f+pencil*.07f;

            swanDetail(
                {x,.794f,-1.40f},
                {.012f,.012f,.16f},
                {.72f,.51f,.16f},
                .35f+pencil*.17f
            );
        }


        for(int page=0;page<4;page++) {
            swanDetail(
                {
                    -3.40f+page*.012f,
                    .783f+page*.004f,
                    -2.02f+page*.007f
            },
                {.19f,.004f,.25f},
                {.77f,.75f,.65f},
                page*.055f
            );
        }




        {
            glm::vec3 ceramic(.78f,.76f,.66f);


            for(int segment=0;segment<24;segment++) {
                float a=segment*6.2831853f/24.0f;

                swanDetail(
                    {
                        -5.04f+std::cos(a)*.041f,
                        .835f,
                        -1.50f-std::sin(a)*.041f
                },
                    {.012f,.105f,.014f},
                    ceramic,
                    a
                );
            }


            swanDetail(
                {-5.04f,.79f,-1.50f},
                {.075f,.018f,.075f},
                ceramic
            );


            swanDetail(
                {-5.04f,.851f,-1.50f},
                {.058f,.004f,.058f},
                {.12f,.065f,.025f}
            );


            swanDetail(
                {-4.981f,.865f,-1.50f},
                {.038f,.014f,.018f},
                ceramic
            );

            swanDetail(
                {-4.963f,.835f,-1.50f},
                {.014f,.065f,.018f},
                ceramic
            );

            swanDetail(
                {-4.981f,.805f,-1.50f},
                {.038f,.014f,.018f},
                ceramic
            );
        }


        for(int book=0;book<3;book++) {
            glm::vec3 cover=
            book==0?
            glm::vec3(.30f,.19f,.12f):
            book==1?
            glm::vec3(.24f,.31f,.26f):
            glm::vec3(.38f,.25f,.19f);

            float y=.80f+book*.044f;

            swanDetail(
                {-6.13f,y,-1.42f},
                {.25f,.042f,.19f},
                cover,
                book*.075f
            );

            swanDetail(
                {-6.13f,y,-1.42f},
                {.237f,.026f,.175f},
                {.70f,.67f,.57f},
                book*.075f
            );
        }

}

void Game::swanDetail(glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float angle) {
            glm::mat4 pose=glm::translate(
                glm::mat4(1),position
            );

            pose=glm::rotate(
                pose,angle,
                glm::vec3(0,1,0)
            );

            pose=glm::scale(
                pose,dimensions
            );

            shader.setMat4("model",pose);
            shader.setVec3("baseColor",color);
            shader.setInt("hasTexture",false);

            box.Draw(shader);
}
