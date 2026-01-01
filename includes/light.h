#pragma once

#include <glm/glm.hpp>

#include "object.h"

struct Light
{
  glm::vec4 position;
  glm::vec4 color;
  float intensity;
  Object object;

  Light(glm::vec4 p, glm::vec4 c, float i, const Object &object);
  void setPosition(glm::vec3 newPos);
};