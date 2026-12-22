#pragma once
#include "character.h"
class GameAudio;
#include "controls.h"
#include "collision.h"
#include "ui.h"

bool canInteract(glm::vec3 playerPos,glm::vec3 direction,glm::vec3 target,float maxDistance=2.8f,float maxAngle=35.0f);
glm::vec3 lookDirection(float yaw,float pitch);
bool cameraClearOfPlayer(glm::vec3 cameraPos,glm::vec3 playerPos);
bool warningActive(double timeLeft);
float countdownRedLight(double timeLeft,double failureTime);
bool correctNumbers(const std::string& input);

class Game {
public:
    explicit Game(GLFWwindow* window);
    ~Game();
    bool initialize(int argc,char** argv);
    int run(int argc);

private:
    struct SwanEffects {
        float cupboardAngle,lidAngle,tonearmAngle,recordAngle;
        bool blackout,apparition,objectsFlying;
        float pulse,motionTime,motion;
    };

     
    void drawBeachGround(double now);
    void drawCampfire(double now,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up);
    void drawJungle();
    void drawWreckage();
    void naturalPiece(glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float yawAngle,float tiltAngle);
    void drawUndergrowth();
    void drawShoreDetails();
    void tentProp(glm::vec3 tent,glm::vec3 local,glm::vec3 dimensions,glm::vec3 color);
    void drawSleepingTent();
    void drawSupplyTent();
    void drawRestingTent();
    void drawCampSupplies();
     
    bool loadSwanAssets();
    bool initializeDisplays();
    void initializePropMeshes(const std::vector<Vertex>& cubeVertices,const std::vector<unsigned int>& cubeIndices);
    void initializeState(int argc,char** argv);
     
    void drawCrateContents(float time);
    void drawSuitcaseContents(float time);

     
    void swanDetail(glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float angle=0.0f);
    void drawDeskDecor();
    void drawBedStorage();
    void drawIndustrialDecor();
    void drawVaccineAnimation(glm::mat4 medicalFrame);
    void drawSecurityPanel();
    void drawBeerAnimation(float time,glm::mat4 crateFrame);
    void drawSwanParticles(double now,bool objectsFlying,float electromagneticPulse,glm::vec3 cameraPos,glm::vec3 renderTarget,glm::vec3 renderUp);
     
    void wildlifePart(const glm::mat4& parent,glm::vec3 position,glm::vec3 dimensions,glm::vec3 color,float angle);
    void drawBirds(float wildlifeTime);
    void drawButterflies(float wildlifeTime);
     
    void menuRect(float x,float y,float w,float h,glm::vec3 color);
    void menuText(const std::string& message,float x,float y,float scale,glm::vec3 color);
    void drawMenuBackground(float menuNow,int frameWidth,int frameHeight);
    void drawMainMenuPage(float mouseX,float mouseY,bool clicked,bool activate,bool upPressed,bool downPressed,int& selectedMenu,int& menuPage,bool& menuRunning);
    void drawMenuSubpage(float mouseX,float mouseY,bool clicked,bool escapePressed,int& menuPage,int& selectedMenu);

     
    void cleanup();
    void showMenu();
    void switchScene();
    bool loadBeach();
    int beachFrame(double now,float deltaTime);
    void swanFrame(double now,double elapsed,float deltaTime);

     
    void turnPlayer(float deltaTime);
    void moveBeach(float deltaTime,glm::vec3& forward,glm::vec3& right);
    void moveSwan(float deltaTime);
    void beachCameraKeys();
    void swanCameraKeys(float& mouseX,float& mouseY);
    void beachCamera(glm::vec3 forward,glm::vec3 right,glm::vec3 heldDirection,glm::vec3& cameraPos,glm::vec3& target,glm::vec3& up);
    void swanCamera(float horrorMotionTime,float horrorMotion,glm::vec3& cameraPos,glm::vec3& renderTarget,glm::vec3& renderUp,bool& overviewActive);

     
    void beachLightKeys();
    void swanLightKeys();
    void applyBeachLighting(double now,glm::vec3 cameraPos);
    float applySwanLighting(bool swanBlackout,bool objectsFlying,float electromagneticPulse,glm::vec3 renderTarget);

     
    void tickCountdown(double elapsed);
    int updateBeachInteractions(float deltaTime);
    void updateSwanInteractions(double elapsed,float deltaTime);
    glm::mat4 drawBeachInteractions(float heldBlend,float heldAim,glm::vec3 heldRadioPosition,glm::vec3 heldFlarePosition);
    void drawFlareTrail(glm::mat4 heldFlarePose,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up);
    void drawBunkerDoor();
    void drawCupboard(float visibleCupboardAngle);
    void drawRecordPlayer(float visibleLidAngle,float visibleTonearmAngle,float visibleRecordAngle);

     
    void tickBeachHorror(float deltaTime);
    void tickSwanHorror(double elapsed);
    void updateBeachHorror(float deltaTime,float& cinematicTime,bool& monsterWindow);
    void drawBeachHorror(float cinematicTime,bool monsterWindow,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up);
    SwanEffects updateSwanEffects(double now,double elapsed,float deltaTime);
    void drawSwanHorror(double now,bool swanApparition,bool objectsFlying,float electromagneticPulse,glm::vec3 cameraPos,glm::vec3 renderTarget,glm::vec3 renderUp);

     
    void drawBox(glm::vec3 position,glm::vec3 size,glm::vec3 color,bool textured);
    void placeBeach(SceneAsset& asset,glm::vec3 feet,float extent,float angle);
    void drawBeachEnvironment(double now,glm::vec3 cameraPos,glm::vec3 target,glm::vec3 up);
    void drawWildlife(double now);
    void drawSwanRoom(bool overviewActive,float horrorMotionTime,float horrorMotion,float electromagneticPulse);
    void drawSwanProjector(float horrorMotionTime,float horrorMotion);
    void drawLivingQuarters();
    void drawSwanClockAndProps(float roomWarning);
    void drawEvidence(int texture,glm::mat4 pose,glm::vec3 size);
    void drawSupplyCan(int label,glm::mat4 pose,float diameter,float height);
    void medicalCylinder(glm::mat4 pose,float diameter,float height,glm::vec3 color);
    void medicalBottle(int label,glm::mat4 pose,float diameter,float height);

     
    void drawRadioDisplay();
    void drawSwanDisplays();
    void drawBeachHUD(int nearbyBeachObject);
    void drawSwanHUD(float mouseX,float mouseY);

     
    GLFWwindow* window;
    Shader shader;
    PlayerCharacter jack;
    SceneAsset computer,clock,cupboard,recordPlayer,blastWall,bunkBed,tapeRecorder;
    SceneAsset bunkerDoor,filmProjector,pipeAssembly,deskLamp,officeChair,bookshelf;
    SceneAsset loosePaper,looseBook,metalMug,smokeQuad;
    SceneAsset controlPanels[3];
    Mesh bunkerFrame,bunkerLeaf,bunkerWheel,cupboardBody,cupboardDoor;
    Mesh box,swanEmblem,alarmBulb,supplyPackage,evidencePackage,supplyCaps;
    unsigned int mapTexture=0,concrete=0,emblemTexture=0;
    unsigned int terminalTexture=0,terminalFBO=0,clockTexture=0,clockFBO=0,symbolTexture=0,symbolFBO=0;
    unsigned int supplyTextures[9]={},evidenceTextures[4]={},medicalTextures[5]={};
    std::vector<std::unique_ptr<Mesh>> supplyCans,medicalBottles;

     
    glm::vec3 playerPos{-.6f,1.65f,2.2f},savedPos;
    float yaw=0,pitch=-.05f,savedYaw=0,savedPitch=0;
    float computerScale=0;
    glm::vec3 computerPosition{0},computerTarget{0};
    glm::vec3 alarmPosition{-1.7f,2.9f,-2.62f};
    bool computerActive=false,resetDone=false;
    bool bunkerInteracting=false;
    double bunkerTime=0;
    float bunkerOpening=0,bunkerWheelTurn=0;
    glm::vec3 bunkerTarget{1.4f,1.1f,4.55f};
    bool cupboardInteracting=false;
    bool recordInteracting=false;
    bool recordOpen=false;
    double recordTime=0;
    float lidAngle=0,tonearmAngle=0,recordAngle=0;
    float horrorLidOpening=0,horrorArmMovement=0,horrorRecordAngle=0;
    glm::vec3 recordTarget{-8.0f,.86f,-1.5f};
    double cupboardTime=0;
    float cupboardAngle=0;
    glm::vec3 cupboardTarget{-8.4f,1.60f,-.8f};
    double interactionTime=0,timeLeft=108,lastFrame=0;
    bool horrorActive=false;

     
    enum class CameraView { Perspective, Top, Front, Side };
    CameraView cameraView=CameraView::Perspective;
    bool thirdPerson=true,previousPerspectiveKey=false;
    bool previousViewKeys[4]={false,false,false,false};
    bool previousCameraClick=false;
    bool flashlightOn=true;
    int roomLightLevel=1,alarmLightLevel=0,flashlightLevel=1;
    bool previousLightKeys[4]={false,false,false,false};
    const int lightKeys[4]={GLFW_KEY_F,GLFW_KEY_G,GLFW_KEY_L,GLFW_KEY_P};
    const float roomLightLevels[3]={.30f,.65f,1.0f};
    const float alarmLightLevels[3]={0,.40f,1.0f};
    const float flashlightLevels[3]={.65f,1.2f,2.0f};
    const CameraView buttonViews[4]={CameraView::Top,CameraView::Front,CameraView::Side,CameraView::Perspective};
    const char* buttonLabels[4]={"TOP [1]","FRONT [2]","SIDE [3]","PERSPECTIVE [4]"};
    const float buttonLeft[4]={690,818,946,1074};
    const float buttonWidth[4]={120,120,120,186};
    bool playerMoving=false;
    float playerFacing=0;

     
    double horrorTime=0;
    float flyingAmount=0, flyingTime=0;
    struct LooseObject {
        glm::vec3 position,velocity{0},rotation{0},spin{0};
        float gustTimer=0;
        bool disturbed=false;
    };
    std::mt19937 debrisRandomizer;
    std::uniform_real_distribution<float> debrisRandom{0.0f,1.0f};
    std::vector<LooseObject> looseObjects;
    bool debrisWasActive=false;

    int swanGhostCycle=-1;
    bool swanGhostPlaced=false;
    glm::vec3 swanGhostPosition{0};
    float blastDoorProgress=0;
    double clockFailureTime=-1;
    float clockFlipProgress=0;
    bool clockShowingSymbols=false;
    bool interactionClosing=false;
    void updateClockFlip(float deltaTime);
    bool projectorManual=false,projectorPlaying=false;
    bool projectorWasHorror=false,projectorAudioStarted=false;
    float projectorTime=0;
    int projectorFrame=-1;
    unsigned int projectorTexture=0;
    Mesh projectorScreen,projectorBeamMesh;
    std::vector<unsigned int> projectorOffsets;
    const glm::vec3 projectorTarget{2.45f,1.03f,-1.0f};
    bool initializeProjector();
    void updateProjector(float deltaTime);
    void drawProjectorFilm();
    void drawProjectorBeam();
    double exitTime=-1;
    bool invalidEntry=false;
    std::string terminal=">:";

     
    SceneAsset beachPlane,blueShelter,whiteShelter,greyShelter;
    SceneAsset beachCrate,beachRadio,beachSuitcase,beachFlare,beachJungle,blackRock;
    float beachHorrorAmount=0;

     
    int ghostStage=0;
    int horrorCycle=-1;
    glm::vec3 secondGhostPosition{0};
    glm::vec3 ghostPosition{0};

    bool monsterSpawned=false;
    glm::vec3 monsterPosition{0};

    double previousBeachHorrorTime=-1;

     
    bool beachFlashlightOn=true;
    int beachFlashLevel=1;
    int beachSunLevel=2;
    int beachFireLevel=1;

    const float beachSunLevels[3]={.20f,.60f,1.0f};
    const float beachFireLevels[3]={0.0f,2.8f,5.0f};

    const glm::vec3 campfirePosition{1.0f,.65f,5.0f};
    int beachInteraction=-1;
    float beachInteractionTime=0;
    glm::vec3 beachInteractionTarget{0};
    glm::vec3 radioKnobPivot{0},radioAntennaBase{0};
    unsigned int beachRadioTexture=0,beachRadioFBO=0;
    const glm::vec3 beachTargets[4]={{3,.65f,1},{6.6f,.64f,2},{10,.25f,2},{7.25f,.63f,2}};
    const float beachDurations[4]={8.0f,8.8f,10.0f,4.8f};
    const char* beachNames[4]={"OPEN SUPPLY CRATE","USE EMERGENCY RADIO","OPEN SUITCASE","FIRE SIGNAL FLARE"};
    bool beachLoaded=false,beachScene=false,previousSceneKey=false;
    glm::vec3 beachPos{0,1.65f,10},swanPos{0};
    float beachYaw=0,beachPitch=-.08f,swanYaw=0,swanPitch=0;
    unsigned int beachSand=0;

     
    bool beachAnimationCheck=false;
    int checkedBeachObjects=0;
    bool beachMotionSeen[4]={false,false,false,false};
    bool heldRadioPreview=false,heldFlarePreview=false;
    std::unique_ptr<GameAudio> gameAudio;
};
