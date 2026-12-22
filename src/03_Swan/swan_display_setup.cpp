#include "game.h"

bool Game::initializeDisplays() {
    glGenVertexArrays(1,&textVAO);
    glGenBuffers(1,&textVBO);
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER,textVBO);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,Normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,TexCoords));
    glEnableVertexAttribArray(2);


    glGenTextures(1,&terminalTexture);
    glBindTexture(GL_TEXTURE_2D,terminalTexture);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1024,1024,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1,&terminalFBO);
    glBindFramebuffer(GL_FRAMEBUFFER,terminalFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,terminalTexture,0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) {
        std::cerr<<"Cannot create terminal display\n";
        return false;
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);

    glGenTextures(1,&clockTexture);
    glBindTexture(GL_TEXTURE_2D,clockTexture);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1000,256,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1,&clockFBO);
    glBindFramebuffer(GL_FRAMEBUFFER,clockFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,clockTexture,0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) return false;
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    shader.use();
    shader.setInt("clockDigits",7);
    shader.setInt("blastMap",5);

    glGenTextures(1,&symbolTexture);
    glBindTexture(GL_TEXTURE_2D,symbolTexture);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1000,256,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1,&symbolFBO);
    glBindFramebuffer(GL_FRAMEBUFFER,symbolFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,symbolTexture,0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) return false;
    shader.setInt("clockSymbols",6);
    shader.setFloat("clockFailureTime",-1);
    shader.setMat4("projection",glm::ortho(0.0f,1000.0f,0.0f,256.0f,-1.0f,1.0f));
    shader.setMat4("view",glm::mat4(1));
    glViewport(0,0,1000,256);
    glDisable(GL_DEPTH_TEST);
    for(int panel=0;panel<5;panel++) {
        glEnable(GL_SCISSOR_TEST);
        glScissor(panel*200,0,200,256);
        if(panel>=3) glClearColor(.65f,.012f,.018f,1);
        else glClearColor(.012f,.012f,.012f,1);
        glClear(GL_COLOR_BUFFER_BIT);
        drawClockSymbol(shader,panel);
    }
    glDisable(GL_SCISSOR_TEST);
    glEnable(GL_DEPTH_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    int screenMeshes=0;
    for(auto& mesh:computer.meshes) {
        for(auto& texture:mesh->textures) {
            if(lower(texture.path).find("monitor_basecolor")!=std::string::npos) {
                texture.id=terminalTexture;
                texture.path="swan-terminal";
                screenMeshes++;
            }
        }
    }
    if(screenMeshes!=1) {
        std::cerr<<"Expected one monitor glass mesh, found "<<screenMeshes<<"\n";
        return false;
    }
    return true;
}
