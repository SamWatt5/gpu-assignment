// Author: Sam Watts
#pragma once

#include "wrapper_glfw.h"
#include <glm/glm.hpp>
using namespace glm;

class fog_particle {
public:
  fog_particle(GLuint number, GLfloat dist, GLfloat sp);
  ~fog_particle();

  void create();
  void draw();
  void animate();
  void updateParams(GLfloat dist, GLfloat sp);

  glm::vec3 *vertices;
  glm::vec3 *colours;
  glm::vec3 *velocity;

  GLuint numpoints;
  GLuint vertex_buffer;
  GLuint colour_buffer;

  GLfloat speed;
  GLfloat maxdist;
};
