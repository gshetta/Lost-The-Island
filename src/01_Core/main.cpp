#include "game.h"

int main(int argc,char** argv) {
    if(argc>1 && std::string(argv[1])=="--self-test") {
        bool passed=correctNumbers("4 8 15 16 23 42") && !correctNumbers("4 8 15 16 23 41") && !correctNumbers("") && !warningActive(5.01) && warningActive(5) && warningActive(0) && countdownRedLight(4,.1)==0 && countdownRedLight(4,.3)==0 && countdownRedLight(108,10)==0 && countdownRedLight(0,.1)==0 && countdownRedLight(0,1.44)==0 && countdownRedLight(0,1.45)==1 && countdownRedLight(0,10.8)==1 && clockText(108)=="108:00" && clockText(107)=="107:00" &&
        clockText(0)=="000:00" && canInteract({0,1.6f,2},{0,0,-1},{0,1.6f,0}) &&
        !canInteract({0,1.6f,2},{0,0,1},{0,1.6f,0}) &&
        !canInteract({0,1.6f,5},{0,0,-1},{0,1.6f,0});

        computerTyping=true;
        interactionKey(nullptr,GLFW_KEY_4,0,GLFW_PRESS,0);
        interactionKey(nullptr,GLFW_KEY_SPACE,0,GLFW_PRESS,0);
        interactionKey(nullptr,GLFW_KEY_KP_8,0,GLFW_PRESS,0);
        passed=passed && enteredNumbers=="4 8";
        interactionKey(nullptr,GLFW_KEY_BACKSPACE,0,GLFW_PRESS,0);
        passed=passed && enteredNumbers=="4 ";
        interactionKey(nullptr,GLFW_KEY_ENTER,0,GLFW_PRESS,0);
        passed=passed && submitNumbers && !correctNumbers(enteredNumbers);
        enteredNumbers="4 8 15 16 23 42";
        passed=passed && correctNumbers(enteredNumbers);
        computerTyping=false;submitNumbers=false;enteredNumbers.clear();
        interactionKey(nullptr,GLFW_KEY_4,0,GLFW_PRESS,0);
        passed=passed && enteredNumbers.empty();

        passed=passed && canWalkTo({-3.4f,1.65f,1.4f},{-4.6f,1.65f,1.4f},0)
        && !canWalkTo({-3.4f,1.65f,1.4f},{-4.6f,1.65f,1.4f},1)
        && !canWalkTo({-4.6f,1.65f,1.4f},{-3.4f,1.65f,1.4f},1)
        && !canWalkTo({-3.4f,1.65f,-2},{-4.6f,1.65f,-2},0)
        && canWalkTo({-3.4f,1.65f,1.4f},{-4.6f,1.65f,1.4f},.4f)
        && !canWalkTo({-3.4f,1.65f,1.4f},{-4.6f,1.65f,1.4f},.7f)
        && !canWalkTo({-11,1.65f,1},{-12,1.65f,1},0)
        && canWalkTo({0,1.65f,1},{0,1.65f,-1.5f},0)
        && !canWalkTo({-2.5f,1.65f,-1},{-2.5f,1.65f,-2},0)
        && canWalkTo({2.5f,1.65f,-1},{2.5f,1.65f,-2},0)
        && canWalkTo({2.5f,1.65f,2.1f},{3.1f,1.65f,2.1f},0)
        && canWalkTo({0,1.65f,3},{1,1.65f,3},0)
        && !canWalkTo({2.45f,1.65f,.5f},{2.45f,1.65f,-1.0f},0)
        && !canWalkTo({6,1.65f,0},{6,1.65f,3},0)
        && !canWalkTo({1.8f,1.65f,6},{1.8f,1.65f,7.3f},0)
        && !canWalkTo({6,1.65f,7},{6.9f,1.65f,7},0)
        && !canWalkTo({0,1.65f,7},{0,1.65f,7.9f},0)
        && !canWalkTo({-5,1.65f,4},{-5,1.65f,5.1f},0)
        && !canWalkTo({-2.3f,1.65f,1},{-2.3f,1.65f,0},0)
        && !canWalkTo({-1.75f,1.65f,6},{-1.75f,1.65f,7.3f},0)
        && canWalkTo({-2.55f,1.65f,1.4f},{-2.55f,1.65f,1.1f},0)
        && canInteract({-2.55f,1.65f,1.1f},{0,0,-1},{-2.55f,1.65f,-1.25f});
        passed=passed && canWalkTo({2.45f,1.65f,2},{2.45f,1.65f,1},0)
        && !canWalkTo({-8.5f,1.65f,0},{-8.8f,1.65f,0},0)
        && !canWalkTo({-5,1.65f,-2},{-5,1.65f,-2.3f},0);
        passed=passed && !beachCanWalkTo({7,1.65f,2}) && !beachCanWalkTo({6.0f,1.65f,2}) && beachCanWalkTo({7,1.65f,3}) && !beachCanWalkTo({3,1.65f,1}) && !beachCanWalkTo({10,1.65f,2}) && beachCanWalkTo({0,1.65f,10}) && !beachCanWalkTo({0,1.65f,-16});
        passed=passed && !cameraClearOfPlayer({0,1.8f,0},{0,1.65f,0})
        && !cameraClearOfPlayer({.6f,2.8f,.4f},{0,1.65f,0})
        && cameraClearOfPlayer({0,2.0f,2},{0,1.65f,0});
        std::cout<<"Typing, countdown, passage, beach and door collision and camera clearance checks: "<<passed<<"\n";
        return passed?0:1;
    }
    if(!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window=glfwCreateWindow(1280,800,"LOST: THE ISLAND",nullptr,nullptr);
    if(!window){glfwTerminate();return 1;}
    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){glfwDestroyWindow(window);glfwTerminate();return 1;}
    glfwSwapInterval(1);
    glfwSetKeyCallback(window,interactionKey);
    glEnable(GL_DEPTH_TEST);
    int result;
    {
        Game game(window);
        result=game.initialize(argc,argv)?game.run(argc):1;
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}

int Game::run(int argc) {
    if(argc==1) showMenu();
    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        double now=glfwGetTime();
        double elapsed=std::max(0.0,now-lastFrame);
        lastFrame=now;
        float deltaTime=std::min(float(elapsed),.05f);
        switchScene();
        if(beachScene) {
            int result=beachFrame(now,deltaTime);
            if(result>=0) return result;
        } else {
            swanFrame(now,elapsed,deltaTime);
        }
    }
    cleanup();
    return 0;
}
