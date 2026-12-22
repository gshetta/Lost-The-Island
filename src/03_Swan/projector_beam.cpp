#include "game.h"

void Game::drawProjectorBeam() {
    if(!projectorPlaying || projectorFrame<0) return;
    if(!projectorBeamMesh.VAO) {
        glm::vec3 lens(2.45f,1.13f,-1.28f);
        glm::vec3 corners[]={{1.18f,1.423125f,-2.82f},{4.12f,1.423125f,-2.82f},
            {4.12f,3.076875f,-2.82f},{1.18f,3.076875f,-2.82f}};
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        for(int side=0;side<4;side++) {
            unsigned int start=unsigned(vertices.size());
            vertices.push_back({lens,{0,1,0},{0,0}});
            vertices.push_back({corners[side],{0,1,0},{0,1}});
            vertices.push_back({corners[(side+1)%4],{0,1,0},{1,1}});
            indices.insert(indices.end(),{start,start+1,start+2});
        }
        projectorBeamMesh=Mesh(vertices,indices,{});
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glDepthMask(GL_FALSE);
    shader.setMat4("model",glm::mat4(1));
    shader.setInt("projectorBeam",true);
    shader.setFloat("projectorBeamStrength",horrorActive?.06f:.025f);
    projectorBeamMesh.Draw(shader);
    shader.setInt("projectorBeam",false);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
