#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "mesh.h"
#include "material.h"

class Object {
public:
  const Mesh *mesh;
  const Material material;
  glm::vec3 position;
  glm::vec3 rotation;
  glm::vec3 scale;

  Object(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, const Material &material, const Mesh *mesh);
  ~Object();
  void draw(const Shader &shader);
};