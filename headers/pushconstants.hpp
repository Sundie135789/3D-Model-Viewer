#pragma once
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
struct PushConstants{
  glm::mat4 mvp;
  glm::vec3 lightDir;
};

