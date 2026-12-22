#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/config.h>
#include "mesh.h"
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <memory>
#include <limits>
#include <map>
#include <cctype>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <functional>
#include <random>
#include <string>
#include <vector>
namespace fs = std::filesystem;

inline float smoothProgress(float x) {
    x = std::clamp(x, 0.0f, 1.0f);
    return x * x * (3.0f - 2.0f * x);
}
