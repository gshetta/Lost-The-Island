#pragma once
#include "models.h"
bool canWalkTo(glm::vec3 from,glm::vec3 to,float doorProgress);
bool beachCanWalkTo(glm::vec3 position);
void buildPlaneCollision(const SceneAsset& asset);

bool planeCanWalkTo(glm::vec3 position);
