#pragma once
#include "common.h"
extern unsigned int textVAO, textVBO;
void drawLabel(Shader& shader, const std::string& label, const glm::mat4& transform, glm::vec3 color);
void drawClockSymbol(Shader& shader,int panel);
glm::mat4 textAt(float x,float y,float z,float scale);
std::string clockText(double timeLeft);
