#include "game.h"

void Game::showMenu() {
    bool menuRunning=true;




    int menuPage=0;

    int selectedMenu=0;

    bool previousClick=false;
    bool previousEnter=false;
    bool previousUp=false;
    bool previousDown=false;
    bool previousEscape=false;


    glfwSetKeyCallback(window,nullptr);

    while(menuRunning &&
        !glfwWindowShouldClose(window)) {
        glfwPollEvents();

        float menuNow=float(glfwGetTime());

        int windowWidth,windowHeight,frameWidth,frameHeight;

        glfwGetWindowSize(window,&windowWidth,&windowHeight);
        glfwGetFramebufferSize(window,&frameWidth,&frameHeight);

        if(frameWidth<=0 || frameHeight<=0)
            continue;

        double cursorX,cursorY;

        glfwGetCursorPos(window,&cursorX,&cursorY);

        float mouseX=
        float(cursorX)*1280/std::max(windowWidth,1);

        float mouseY=
        800-float(cursorY)*800/std::max(windowHeight,1);

        bool click=glfwGetMouseButton(
            window,GLFW_MOUSE_BUTTON_LEFT
        )==GLFW_PRESS;

        bool clicked=click && !previousClick;

        bool enter=glfwGetKey(
            window,GLFW_KEY_ENTER
        )==GLFW_PRESS;

        bool up=glfwGetKey(
            window,GLFW_KEY_UP
        )==GLFW_PRESS;

        bool down=glfwGetKey(
            window,GLFW_KEY_DOWN
        )==GLFW_PRESS;

        bool escape=glfwGetKey(
            window,GLFW_KEY_ESCAPE
        )==GLFW_PRESS;

        bool activate=enter && !previousEnter;

        drawMenuBackground(menuNow,frameWidth,frameHeight);
        glm::vec3 ivory(.86f,.90f,.83f);
        glm::vec3 muted(.55f,.65f,.55f);
        glm::vec3 dark(.045f,.075f,.052f);

        menuText(
            "O C E A N I C   F L I G H T   8 1 5",
            448,740,2.0f,muted
        );

        if(menuPage==0) {
            drawMainMenuPage(mouseX,mouseY,clicked,activate,up && !previousUp,down && !previousDown,selectedMenu,menuPage,menuRunning);
        } else {
            drawMenuSubpage(mouseX,mouseY,clicked,escape && !previousEscape,menuPage,selectedMenu);
        }
        menuText(
            "4   8   15   16   23   42",
            482,55,2.1f,muted
        );

        previousClick=click;
        previousEnter=enter;
        previousUp=up;
        previousDown=down;
        previousEscape=escape;

        glfwSwapBuffers(window);
    }


    shader.setInt("menuBackground",false);
    shader.setInt("unlit",false);

    glEnable(GL_DEPTH_TEST);

    glfwSetKeyCallback(
        window,interactionKey
    );

    interactionRequested=false;
    horrorToggleRequested=false;
    submitNumbers=false;

    previousSceneKey=
    glfwGetKey(window,GLFW_KEY_TAB)==GLFW_PRESS;

    previousCameraClick=
    glfwGetMouseButton(
        window,GLFW_MOUSE_BUTTON_LEFT
    )==GLFW_PRESS;

    lastFrame=glfwGetTime();
}
