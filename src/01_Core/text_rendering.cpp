#include "game.h"
#include "ui.h"
#include "stb_easy_font.h"

unsigned int textVAO, textVBO;
void drawLabel(Shader& shader, const std::string& label, const glm::mat4& transform, glm::vec3 color) {
    std::string mutableText=label;
    std::vector<float> fontBuffer((label.size()+1)*300);
    int quads=stb_easy_font_print(0,0,mutableText.data(),nullptr,fontBuffer.data(),int(fontBuffer.size()*sizeof(float)));
    std::vector<Vertex> vertices;
    const int order[]={0,1,2,0,2,3};
    for(int quad=0;quad<quads;quad++) {
        for(int corner:order) {
            int offset=quad*16+corner*4;
            Vertex vertex;
            vertex.Position={fontBuffer[offset],-fontBuffer[offset+1],0};
            vertex.Normal={0,0,1};
            vertex.TexCoords={0,0};
            vertices.push_back(vertex);
        }
    }
    shader.setMat4("model",transform);
    shader.setInt("hasTexture",false);
    shader.setVec3("baseColor",color);
    shader.setInt("unlit",true);
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER,textVBO);
    glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES,0,int(vertices.size()));
    shader.setInt("unlit",false);
}
void drawClockSymbol(Shader& shader,int panel) {
    std::vector<std::vector<glm::vec2>> strokes;
    if(panel==0) {
        strokes={
            {{.34f,.13f},{.39f,.25f},{.43f,.46f},{.45f,.72f},{.46f,.85f},
                {.50f,.89f},{.56f,.86f},{.58f,.76f},{.58f,.42f}},
            {{.47f,.82f},{.48f,.64f},{.46f,.44f},{.42f,.25f},{.38f,.13f}}
        };
    } else if(panel==1) {
        strokes={
            {{.76f,.22f},{.57f,.26f},{.39f,.33f},{.29f,.44f},{.27f,.58f},
                {.33f,.72f},{.45f,.79f},{.59f,.79f},{.67f,.73f},{.67f,.64f},
                {.60f,.59f},{.51f,.62f},{.50f,.69f}}
        };
    } else if(panel==2) {
        strokes={
            {{.52f,.27f},{.42f,.42f},{.39f,.57f},{.42f,.72f},{.51f,.87f},
                {.56f,.73f},{.58f,.57f},{.55f,.43f},{.47f,.30f}},
            {{.51f,.72f},{.50f,.27f}},
            {{.25f,.22f},{.75f,.22f},{.75f,.16f},{.25f,.16f},{.25f,.22f}}
        };
    } else if(panel==3) {
        strokes={
            {{.20f,.23f},{.78f,.23f}},
            {{.32f,.26f},{.27f,.39f},{.25f,.57f},{.21f,.70f},{.17f,.75f},
                {.25f,.78f},{.32f,.75f},{.34f,.65f},{.44f,.62f},{.50f,.53f},
                {.60f,.43f},{.70f,.36f},{.82f,.28f},{.75f,.25f},{.62f,.27f},
                {.48f,.34f},{.36f,.43f},{.31f,.55f}},
            {{.40f,.51f},{.46f,.42f},{.59f,.34f},{.72f,.28f}},
            {{.38f,.35f},{.38f,.24f}},
            {{.51f,.30f},{.53f,.24f}}
        };
    } else {
        strokes={
            {{.29f,.84f},{.38f,.68f},{.47f,.51f},{.61f,.35f},{.70f,.34f}},
            {{.61f,.35f},{.55f,.23f}},
            {{.62f,.35f},{.80f,.34f}}
        };
    }
    std::vector<Vertex> vertices;
    for(const auto& stroke:strokes) {
        for(size_t point=1;point<stroke.size();point++) {
            glm::vec2 start(panel*200+stroke[point-1].x*200,stroke[point-1].y*256);
            glm::vec2 end(panel*200+stroke[point].x*200,stroke[point].y*256);
            glm::vec2 direction=glm::normalize(end-start);
            glm::vec2 edge(-direction.y*3.5f,direction.x*3.5f);
            glm::vec2 corners[]={start+edge,start-edge,end-edge,end+edge};
            const int order[]={0,1,2,0,2,3};
            for(int corner:order) {
                Vertex vertex;
                vertex.Position=glm::vec3(corners[corner],0);
                vertex.Normal=glm::vec3(0,0,1);
                vertex.TexCoords=glm::vec2(0);
                vertices.push_back(vertex);
            }
        }
    }
    shader.setMat4("model",glm::mat4(1));
    shader.setInt("hasTexture",false);
    shader.setInt("unlit",true);
    if(panel<3) shader.setVec3("baseColor",glm::vec3(.85f,.025f,.025f));
    else shader.setVec3("baseColor",glm::vec3(.012f));
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER,textVBO);
    glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES,0,int(vertices.size()));
    shader.setInt("unlit",false);
}

glm::mat4 textAt(float x,float y,float z,float scale) {
    return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(scale));
}
std::string clockText(double timeLeft) {
    int displayedSeconds=int(std::ceil(std::max(timeLeft,0.0)*60.0));
    std::ostringstream text;
    text<<std::setfill('0')<<std::setw(3)<<displayedSeconds/60<<":"<<std::setw(2)<<displayedSeconds%60;
    return text.str();
}

