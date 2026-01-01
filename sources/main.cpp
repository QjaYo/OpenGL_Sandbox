#define _CRT_SECURE_NO_WARNINGS
#define GLM_FORCE_SWIZZLE

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <vector>

#include "callback.h"
#include "shader.h"
#include "shapeGenerator.h"
#include "mesh.h"
#include "vertex.h"
#include "material.h"
#include "constant.h"
#include "light.h"
#include "texture.h"
#include "object.h"

// setttings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

bool b_play = true;
float fovy = 45.0f;
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
std::vector<Light> lights;

// time variables
float dt = 0.0f;
float last_time = 0.0f;
float accumulated_time = 0.0f;

//functions
void addPointLights(glm::vec4 pos, glm::vec4 color, float intensity, Mesh *shapeMesh, glm::vec3 scale)
{
  // Lights
  lights.push_back(Light(
    pos,
    color,
    intensity,
    Object(
      glm::vec3(pos),
      glm::vec3(0.0f),
      scale,
      Material(),
      shapeMesh
    )
  ));
}

void setUniforms_global(Shader &shader)
{
  shader.use();

  // Matrices
  glm::mat4 viewMatrix = glm::lookAt(cameraPosition, cameraPosition + cameraFront, cameraUp);
  shader.setMat4("viewMatrix", viewMatrix);

  glm::mat4 projMatrix = glm::perspective(glm::radians(fovy), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
  shader.setMat4("projMatrix", projMatrix);

  // Camera
  shader.setVec3("cameraPosition", cameraPosition);
}

void setUniforms_light(Shader &shader)
{
  shader.use();
  shader.setInt("n_lights", (int)lights.size());

  // Lights
  for (int i = 0; i < lights.size(); i++)
  {
    std::string name = "lights[" + std::to_string(i) + "]";
    shader.setLight(name, lights[i]);
    shader.setFloat("lightRadius[" + std::to_string(i) + "]", lights[i].object.scale.x);
    shader.setFloat("attenuation_exp[" + std::to_string(i) + "]", 3.0);
  }
}

int main()
{
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
  if (window == NULL)
  {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  // register callbacks
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetScrollCallback(window, scroll_callback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  // settings
  glEnable(GL_DEPTH_TEST);

  // Shaders
  Shader phongShader(SHADER_PATH "phong_vshader.glsl", SHADER_PATH "phong_fshader.glsl");
  Shader lightShader(SHADER_PATH "light_vshader.glsl", SHADER_PATH "light_fshader.glsl");

  // Meshes
  Mesh *sphereMesh = ShapeGenerator::createSphere();
  Mesh *cubeMesh = ShapeGenerator::createCube();
  Mesh *quadMesh = ShapeGenerator::createQuad();

  // Lights
  addPointLights(
    glm::vec4(1.0f, 0.0f, 0.0f, 1.0f),
    glm::vec4(1.0f, 1.0f, 0.0f, 1.0f),
    0.5f,
    sphereMesh,
    glm::vec3(1.0f)
  );
  addPointLights(
    glm::vec4(2.0f, 1.0f, 1.0f, 1.0f),
    glm::vec4(0.0f, 0.0f, 1.0f, 1.0f),
    0.5f,
    sphereMesh,
    glm::vec3(1.0f)
  );

  // Textures
  Texture brickWall("DIFFUSE");
  brickWall.load2D(TEXTURE_PATH "brickwall.jpg");

  // Materials
  Material quadMaterial(
    glm::vec3(0.1f),
    glm::vec3(0.5f),
    glm::vec3(0.5f),
    32.0f
  );
  quadMaterial.addTexture(&brickWall);
  quadMaterial.activateDiffuseMaps();

  // Objects
  Object quad(
    glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    quadMaterial,
    quadMesh
  );

  while (!glfwWindowShouldClose(window))
  {
    // Update time
    float current_time = static_cast<float>(glfwGetTime());
    dt = current_time - last_time;
    last_time = current_time;
    if (b_play)
      accumulated_time += dt;

    processInput(window);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Draw General Objects
    phongShader.use();
    setUniforms_global(phongShader);
    setUniforms_light(phongShader);
    //sphere->draw(phongShader);
    //cube->draw(phongShader);
    quad.draw(phongShader);

    // Draw Lights
    float angVelocity = 2.0f; // rad/s
    float rotRadius = 7.0f;
    glm::mat4 rot = glm::rotate(glm::mat4(1.0f), angVelocity * accumulated_time, glm::vec3(0.0f, 1.0f, 0.0f)) * rotRadius;
    lights[0].setPosition(glm::vec3(rot * glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)));

    lightShader.use();
    setUniforms_global(lightShader);
    setUniforms_light(lightShader);
    for (int i = 0; i < lights.size(); i++)
    {
      lights[i].object.draw(lightShader);
    }
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  delete sphereMesh;
  delete cubeMesh;
  delete quadMesh;

  glfwTerminate();
  return 0;
}