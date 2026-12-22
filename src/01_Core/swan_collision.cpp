#include "game.h"

bool canWalkTo(glm::vec3 from,glm::vec3 to,float doorProgress) {
    if(to.x< -8.65f || to.x>4.65f || to.z< -2.65f || to.z>4.65f) return false;
    if(to.x< -4.0f && (to.z>3.15f || to.z< -2.15f)) return false;
    bool atPassage=std::min(from.x,to.x)< -3.72f && std::max(from.x,to.x)> -4.28f;
    if(atPassage) {
        if(to.z< -.90f || to.z>2.70f) return false;
        if(4.0f*(1.0f-doorProgress)<1.90f) return false;
    }
    if(to.x< -1.05f && to.x> -3.95f && to.z< -.70f) return false;
    if(to.x>1.30f && to.x<3.60f && to.z> -1.90f && to.z< -.05f) return false;
    if(to.x>.40f && to.x<2.40f && to.z>4.15f) return false;
    if(to.x>2.50f && to.x<4.50f && to.z>4.15f) return false;
    if(to.x> -3.0f && to.x< -.50f && to.z>4.10f) return false;
    if(to.x> -3.0f && to.x< -1.55f && to.z> -.65f && to.z<.70f) return false;
    if(to.x>3.65f && to.z> -.95f && to.z<4.15f) return false;
    if(to.x> -9.00f && to.x< -7.00f && to.z< -.95f) return false;
    if(to.x> -6.70f && to.x< -4.50f && to.z< -.95f) return false;
    if(to.x> -8.85f && to.x< -6.35f && to.z>1.35f) return false;
    return true;
}
