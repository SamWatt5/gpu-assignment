// Author: Sam Watts
// Header file for farm object
#pragma once

#include "glm/gtc/matrix_transform.hpp"
#include "obj_loader.h"
#include "tools/example_objects/quad_tex.h"
#include "wrapper_glfw.h"
#include <glm/glm.hpp>
#include <iostream>
using namespace glm;
#include <stack>

class Farm {
public:
  Farm();
  ~Farm();

  void makeFarm(GLuint groundTexID, GLuint fenceTexID);
  void drawFarm(std::stack<mat4> &model, GLuint modelID, GLuint colourmodeID,
               GLuint shininessID, GLuint shadowSourceID, GLuint groundTexID,
               GLuint fenceTexID, int drawmode);

private:
  Quad ground;
  object_ldr fence;
};
