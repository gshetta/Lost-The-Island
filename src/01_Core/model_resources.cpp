#include "game.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

std::string lower(std::string value) {
    for (char& character : value) character = char(std::tolower(static_cast<unsigned char>(character)));
    return value;
}
std::string textureKey(std::string value) {
    value = lower(value);
    for (const std::string suffix : {"_basecolor", "_basecolour", "_base_color", "_diffuse", "_pbr"}) {
        size_t position = value.find(suffix);
        if (position != std::string::npos) value.erase(position);
    }
    value.erase(std::remove_if(value.begin(), value.end(), [](unsigned char c) { return !std::isalnum(c); }), value.end());
    return value;
}
unsigned int radioLCDMask=0;
glm::vec4 radioLCDAtlas(0);
unsigned int loadImage(const fs::path& path) {
    int width, height, channels;
    unsigned char* pixels = stbi_load(path.string().c_str(), &width, &height, &channels, 4);
    if (!pixels) { std::cerr << "IMAGE FAILED " << path << "\n"; return 0; }
    if(path.filename()=="r_low_DefaultMaterial_BaseColor.png") {
        std::vector<unsigned char> mask(width*height*2,0);
        int minX=width,minY=height,maxX=0,maxY=0;
        for(int y=int(height*.39f);y<int(height*.54f);y++) {
            int left=width,right=-1,total=0,greenSum=0;
            for(int x=int(width*.14f);x<int(width*.25f);x++) {
                int pixel=(y*width+x)*4;
                int r=pixels[pixel],g=pixels[pixel+1],b=pixels[pixel+2];
                if(r>65 && g>55 && b<35 && r>g) {
                    left=std::min(left,x);right=std::max(right,x);greenSum+=g;total++;
                }
            }
            if(total<8) continue;
            minX=std::min(minX,left);maxX=std::max(maxX,right);
            minY=std::min(minY,y);maxY=std::max(maxY,y);
            int shade=greenSum/total;
            for(int x=left;x<=right;x++) {
                int pixel=(y*width+x)*2;
                mask[pixel]=255;
                if(x==left || x==right) mask[pixel]=110;
                mask[pixel+1]=static_cast<unsigned char>(shade);
            }
        }
        if(minX>=maxX || minY>=maxY) { stbi_image_free(pixels);std::cerr<<"LCD texture region missing\n";return 0; }
        radioLCDAtlas={float(minX)/width,float(minY)/height,float(maxX-minX)/width,float(maxY-minY)/height};
        glGenTextures(1,&radioLCDMask);glBindTexture(GL_TEXTURE_2D,radioLCDMask);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RG8,width,height,0,GL_RG,GL_UNSIGNED_BYTE,mask.data());
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    }
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(pixels);
    return texture;
}


void SceneAsset::draw(Shader& shader, const glm::mat4& placement) {
    shader.setVec3("baseColor",glm::vec3(1));
    shader.setMat4("model",placement*model);
    for(size_t part=0;part<meshes.size();part++) {
        auto& mesh=meshes[part];
        shader.setVec3("baseColor",meshTints[part]);
        if(part<partTransforms.size()) shader.setMat4("model",placement*model*partTransforms[part]);
        shader.setInt("radioBody",radioScreen && part==0);
        shader.setInt("hasTexture",!mesh->textures.empty());
        bool terminalSurface = !mesh->textures.empty() && mesh->textures[0].path == "swan-terminal";
        shader.setInt("unlit",terminalSurface);
        mesh->Draw(shader);
        shader.setInt("unlit",false);
        shader.setInt("radioBody",false);
    }
}

void Game::drawBox(glm::vec3 position,glm::vec3 size,glm::vec3 color,bool textured) {
    shader.setMat4("model",glm::scale(glm::translate(glm::mat4(1),position),size));
    shader.setVec3("baseColor",color);
    shader.setInt("hasTexture",textured);
    shader.setInt("architecturalSurface",textured);
    box.Draw(shader);
    shader.setInt("architecturalSurface",false);
}
