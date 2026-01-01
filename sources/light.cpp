#include "light.h"

Light::Light(glm::vec4 p, glm::vec4 c, float i, const Object &obj)
  : position(p), color(c), intensity(i), object(obj) {}

void Light::setPosition(glm::vec3 newPos)
{
  this->position = glm::vec4(newPos, 1.0f);
  this->object.position = newPos;
}