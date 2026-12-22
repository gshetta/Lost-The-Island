#include "game.h"
#include "game_audio.h"
#include "stb_image.h"
#include <fstream>

bool Game::initializeProjector() {
    if(projectorTexture) return true;
    std::ifstream input("assets/video/orientation_frames.bin",std::ios::binary);
    unsigned int count=0;
    if(!input.read(reinterpret_cast<char*>(&count),sizeof(count)) || count==0 || count>20000)
        return false;
    projectorOffsets.resize(count+1);
    if(!input.read(reinterpret_cast<char*>(projectorOffsets.data()),(count+1)*sizeof(unsigned int))) {
        projectorOffsets.clear();
        return false;
    }
    input.seekg(0,std::ios::end);
    if(!std::is_sorted(projectorOffsets.begin(),projectorOffsets.end()) ||
        projectorOffsets.front()<(count+2)*sizeof(unsigned int) ||
        std::streamoff(input.tellg())!=projectorOffsets.back()) {
        projectorOffsets.clear();
        return false;
    }
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1,&projectorTexture);
    glBindTexture(GL_TEXTURE_2D,projectorTexture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,480,270,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
    std::vector<Vertex> vertices={
        {{1.18f,1.423125f,-2.83f},{0,0,1},{0,1}},
        {{4.12f,1.423125f,-2.83f},{0,0,1},{1,1}},
        {{4.12f,3.076875f,-2.83f},{0,0,1},{1,0}},
        {{1.18f,3.076875f,-2.83f},{0,0,1},{0,0}}
    };
    projectorScreen=Mesh(vertices,{0,1,2,0,2,3},{{projectorTexture,"texture_diffuse","orientation film"}});
    return true;
}

void Game::updateProjector(float deltaTime) {
    if(projectorWasHorror && !horrorActive) projectorManual=false;
    bool active=projectorManual || horrorActive;
    if(!active) {
        if(projectorPlaying) gameAudio->stop(GameAudio::OrientationFilm);
        projectorPlaying=false;
        projectorAudioStarted=false;
        projectorWasHorror=horrorActive;
        return;
    }
    if(!projectorPlaying) {
        if(!initializeProjector()) {
            projectorManual=false;
            return;
        }
        projectorTime=0;
        projectorFrame=-1;
        projectorAudioStarted=gameAudio->startFilm(horrorActive);
        projectorPlaying=true;
    } else if(projectorAudioStarted && projectorWasHorror!=horrorActive) {
        gameAudio->setFilmLoop(horrorActive);
    }
    projectorWasHorror=horrorActive;
    projectorTime+=deltaTime;
    if(projectorAudioStarted) {
        float position=gameAudio->filmPosition();
        if(position>=0) projectorTime=position;
    }
    int count=int(projectorOffsets.size())-1;
    float duration=count/25.0f;
    bool ended=projectorAudioStarted?gameAudio->filmEnded():projectorTime>=duration;
    if(!horrorActive && ended) {
        gameAudio->stop(GameAudio::OrientationFilm);
        projectorPlaying=false;
        projectorManual=false;
        projectorAudioStarted=false;
        return;
    }
    if(horrorActive && ended && projectorAudioStarted) {
        projectorAudioStarted=gameAudio->startFilm(true);
        projectorTime=0;
    }
    if(horrorActive && projectorTime>=duration)
        projectorTime=std::fmod(projectorTime,duration);
    int frame=std::clamp(int(projectorTime*25),0,count-1);
    if(frame==projectorFrame) return;
    unsigned int offset=projectorOffsets[frame];
    unsigned int size=projectorOffsets[frame+1]-offset;
    if(size==0 || size>1000000) return;
    std::vector<unsigned char> data(size);
    std::ifstream input("assets/video/orientation_frames.bin",std::ios::binary);
    input.seekg(offset);
    if(!input.read(reinterpret_cast<char*>(data.data()),size)) return;
    int width,height,channels;
    unsigned char* pixels=stbi_load_from_memory(data.data(),int(size),&width,&height,&channels,4);
    if(pixels && width==480 && height==270) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,projectorTexture);
        glTexSubImage2D(GL_TEXTURE_2D,0,0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
        projectorFrame=frame;
    }
    if(pixels) stbi_image_free(pixels);
}

void Game::drawProjectorFilm() {
    if(!projectorPlaying || projectorFrame<0) return;
    float brightness=1.0f;
    if(horrorActive) brightness=.84f+.16f*std::sin(float(horrorTime)*27.0f);
    shader.setMat4("model",glm::mat4(1));
    shader.setVec3("baseColor",glm::vec3(brightness));
    shader.setInt("hasTexture",true);
    shader.setInt("architecturalSurface",false);
    shader.setInt("unlit",true);
    projectorScreen.Draw(shader);
    shader.setInt("unlit",false);
    shader.setInt("hasTexture",false);
}
