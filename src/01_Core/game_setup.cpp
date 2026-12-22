#include "game.h"
#include "game_audio.h"

Game::Game(GLFWwindow* window) : window(window), shader("scene.vert","scene.frag") {}
Game::~Game() = default;

bool Game::initialize(int argc,char** argv) {
    if(!jack.load()) return false;
    if(!loadSwanAssets()) return false;
    std::vector<Vertex> cubeVertices;
    const glm::vec3 faceNormals[]={{0,0,1},{0,0,-1},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0}};
    const glm::vec3 faceCorners[][4]={
        {{-.5f,-.5f,.5f},{.5f,-.5f,.5f},{.5f,.5f,.5f},{-.5f,.5f,.5f}},
        {{.5f,-.5f,-.5f},{-.5f,-.5f,-.5f},{-.5f,.5f,-.5f},{.5f,.5f,-.5f}},
        {{.5f,-.5f,.5f},{.5f,-.5f,-.5f},{.5f,.5f,-.5f},{.5f,.5f,.5f}},
        {{-.5f,-.5f,-.5f},{-.5f,-.5f,.5f},{-.5f,.5f,.5f},{-.5f,.5f,-.5f}},
        {{-.5f,.5f,.5f},{.5f,.5f,.5f},{.5f,.5f,-.5f},{-.5f,.5f,-.5f}},
        {{-.5f,-.5f,-.5f},{.5f,-.5f,-.5f},{.5f,-.5f,.5f},{-.5f,-.5f,.5f}}};
    for(int face=0;face<6;face++) for(int corner=0;corner<4;corner++)
        cubeVertices.push_back({faceCorners[face][corner],faceNormals[face],{float(corner==1||corner==2)*6,float(corner>=2)*6}});
    std::vector<unsigned int> cubeIndices;
    for(int face=0;face<6;face++) for(int index:{0,1,2,0,2,3}) cubeIndices.push_back(face*4+index);

    concrete=loadImage("assets/swan-surfaces/concrete_wall_006_diff_1k.jpg");
    emblemTexture=loadImage("assets/swan-surfaces/Swan_Emblem_BaseColor.png");
    if(!concrete || !emblemTexture) return false;
    box=Mesh(cubeVertices,cubeIndices,{{concrete,"texture_diffuse","worn concrete"}});
    const glm::vec2 emblemCorners[]={
        {-.20f,.50f},{.20f,.50f},{.50f,.20f},{.50f,-.20f},
        {.20f,-.50f},{-.20f,-.50f},{-.50f,-.20f},{-.50f,.20f}};
    std::vector<Vertex> emblemVertices={{{0,0,0},{0,0,1},{.5f,.5f}}};
    std::vector<unsigned int> emblemIndices;
    for(int corner=0;corner<8;corner++) {
        glm::vec2 point=emblemCorners[corner];
        emblemVertices.push_back({{point.x,point.y,0},{0,0,1},{point.x+.5f,.5f-point.y}});
        emblemIndices.insert(emblemIndices.end(),{0,unsigned(corner+1),unsigned((corner+1)%8+1)});
    }
    swanEmblem=Mesh(emblemVertices,emblemIndices,{{emblemTexture,"texture_diffuse","Swan emblem"}});
    std::vector<Vertex> bulbVertices;
    std::vector<unsigned int> bulbIndices;
    for(int ring=0;ring<=16;ring++) {
        float latitude=ring*glm::radians(180.0f)/16;
        for(int side=0;side<=24;side++) {
            float longitude=side*glm::radians(360.0f)/24;
            glm::vec3 normal(std::sin(latitude)*std::cos(longitude),
                std::cos(latitude),std::sin(latitude)*std::sin(longitude));
            bulbVertices.push_back({normal,normal,{side/24.0f,ring/16.0f}});
        }
    }
    for(int ring=0;ring<16;ring++) for(int side=0;side<24;side++) {
        unsigned int top=ring*25+side;
        bulbIndices.insert(bulbIndices.end(),{top,top+25,top+1,top+1,top+25,top+26});
    }
    alarmBulb=Mesh(bulbVertices,bulbIndices,{});
    if(!initializeDisplays()) return false;
    initializePropMeshes(cubeVertices,cubeIndices);
    initializeState(argc,argv);
    gameAudio=std::make_unique<GameAudio>();
    return true;
}
void Game::cleanup() {
    if(projectorTexture) glDeleteTextures(1,&projectorTexture);
    glDeleteTextures(1,&mapTexture);
    glDeleteFramebuffers(1,&symbolFBO);
    glDeleteTextures(1,&symbolTexture);
    glDeleteFramebuffers(1,&clockFBO);
    glDeleteTextures(1,&clockTexture);
    glDeleteFramebuffers(1,&terminalFBO);
    glDeleteTextures(1,&terminalTexture);
    glDeleteBuffers(1,&textVBO);
    glDeleteVertexArrays(1,&textVAO);
    glDeleteTextures(1,&emblemTexture);
    glDeleteTextures(1,&concrete);
    glDeleteProgram(shader.ID);
}

void Game::initializeState(int argc,char** argv) {
    if(argc>1 && std::string(argv[1])=="--cupboard-preview") {
        playerPos=glm::vec3(-7.2f,1.65f,-.8f);
        yaw=-glm::radians(90.0f);
        pitch=0;
    }
    if(argc>1 && std::string(argv[1])=="--record-preview") {
        playerPos=glm::vec3(-8.4f,1.8f,.5f);
        pitch=-.30f;
    }
    if(argc>1 && std::string(argv[1])=="--door-preview") {
        playerPos=glm::vec3(-.8f,1.8f,1.35f);
        yaw=-glm::radians(90.0f);
        pitch=-.08f;
    }
    if(argc>1 && std::string(argv[1])=="--opposite-preview") {
        playerPos=glm::vec3(1.4f,1.65f,2.8f);
        yaw=glm::radians(180.0f);
        pitch=-.05f;
    }
    computerScale=.82f/computer.size.z;
    computerPosition=glm::vec3(-2.55f,.78f+computer.size.y*computerScale*.5f,-1.75f);
    glm::vec3 monitorLow(1e20f),monitorHigh(-1e20f);
    for(auto& mesh:computer.meshes) {
        if(mesh->textures.empty() || mesh->textures[0].path!="swan-terminal") continue;
        for(const Vertex& vertex:mesh->vertices) {
            glm::vec3 point=glm::vec3(computer.model*glm::vec4(vertex.Position,1));
            monitorLow=glm::min(monitorLow,point);monitorHigh=glm::max(monitorHigh,point);
        }
    }
    computerTarget=computerPosition+(monitorLow+monitorHigh)*(.5f*computerScale);
    lastFrame=glfwGetTime();
    if(argc>1 && std::string(argv[1])=="--expired-preview") timeLeft=0;
    playerFacing=yaw+glm::radians(180.0f);
    debrisRandomizer.seed(std::random_device{}());
    for(int paper=0;paper<18;paper++) {
        LooseObject object;
        object.position={-.9f+debrisRandom(debrisRandomizer)*4.6f,.045f,
            1.4f+debrisRandom(debrisRandomizer)*2.4f};
        object.rotation.y=debrisRandom(debrisRandomizer)*6.28f;
        object.gustTimer=debrisRandom(debrisRandomizer)*1.8f;
        looseObjects.push_back(object);
    }
    for(int book=0;book<3;book++) {
        LooseObject object;
        object.position={-2.35f+book*.6f,.85f+book*.28f,4.24f};
        object.rotation.x=glm::radians(90.0f);
        object.gustTimer=.8f+book*.6f;
        looseObjects.push_back(object);
    }
    swanPos=playerPos; swanYaw=yaw; swanPitch=pitch;
    if(argc>1 && std::string(argv[1])=="--beach-preview") beachScene=true;
    beachAnimationCheck=argc>1 && std::string(argv[1])=="--beach-animation-check";
    checkedBeachObjects=0;
    if(beachAnimationCheck) beachScene=true;
    heldRadioPreview=argc>1 && std::string(argv[1])=="--held-radio-preview";
    heldFlarePreview=argc>1 && std::string(argv[1])=="--held-flare-preview";
    int beachPreviewObject=-1;
    if(argc>1) {
        const std::string option=argv[1];
        const char* previews[]={"--beach-crate-preview","--beach-radio-preview","--beach-suitcase-preview","--beach-flare-preview"};
        for(int object=0;object<4;object++) if(option==previews[object]) beachPreviewObject=object;
        if(heldRadioPreview) beachPreviewObject=1;
        if(heldFlarePreview) beachPreviewObject=3;
        if(beachPreviewObject>=0) {
            beachScene=true;beachPos=beachTargets[beachPreviewObject]+glm::vec3(0,0,1.8f);beachPos.y=1.65f;
            beachYaw=0;beachPitch=-.6f;thirdPerson=false;
        }
    }
}
