#pragma once
#include "common.h"
extern bool horrorToggleRequested, interactionRequested, computerTyping, submitNumbers;
extern std::string enteredNumbers;
void interactionKey(GLFWwindow* window,int key,int,int action,int);
