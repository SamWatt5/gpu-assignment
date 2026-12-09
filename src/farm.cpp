// Author: Sam Watts
// Source file for farm object
#include "farm.h"
#include <vector>

Farm::Farm() {}

Farm::~Farm() {}

// Make the farm's ground and fence
void Farm::makeFarm(GLuint groundTexID, GLuint fenceTexID) {
  ground.makeQuad();
  if (!load_texture("assets/grass.jpg", groundTexID, true, true)) {
    std::cout << "Fatal error loading texture: " << std::endl;
    exit(0);
  }

  fence.loadObject("assets/fence.obj", false);
  if (!load_texture("assets/fence.jpg", fenceTexID, true, true)) {
    std::cout << "Fatal error loading texture: " << std::endl;
    exit(0);
  }
}

// Draw the farm's ground and fence
void Farm::drawFarm(std::stack<mat4> &model, GLuint modelID,
                    GLuint colourmodeID, GLuint shininessID,
                    GLuint shadowSourceID, GLuint groundTexID,
                    GLuint fenceTexID, int drawmode) {
  glUniform1ui(colourmodeID, 2);

  glBindTexture(GL_TEXTURE_2D, fenceTexID);

  // I found a good spacing for 3 fences myself here and used ai to create the
  // other 3 sides :)
  std::vector<vec4> fence_positions_and_rotations = {
      // back edge (+z)
      vec4(-0.125f, 0, 0.19f, 0), vec4(0, 0, 0.19f, 0),
      vec4(0.125f, 0, 0.19f, 0),
      // right edge (+x)
      vec4(0.19f, 0, -0.125f, 90), vec4(0.19f, 0, 0, 90),
      vec4(0.19f, 0, 0.125f, 90),
      // front edge (-z)
      vec4(-0.125f, 0, -0.19f, 180), vec4(0, 0, -0.19f, 180),
      vec4(0.125f, 0, -0.19f, 180),
      // left edge (-x)
      vec4(-0.19f, 0, -0.125f, -90), vec4(-0.19f, 0, 0, -90),
      vec4(-0.19f, 0, 0.125f, -90)};

  for (vec4 pos : fence_positions_and_rotations) {
    model.push(model.top());
    {
      model.top() = translate(model.top(), vec3(pos));
      model.top() = scale(model.top(), vec3(0.03f));
      // the fence model was at an angle so the 68 makes it not - pos.a is the
      // real rotation for each fence
      model.top() = rotate(model.top(), radians(68.f + pos.a), vec3(0, 1, 0));
      // recentred fence origin (i used ai for this!)
      model.top() = translate(model.top(), vec3(-0.85f, 0.f, -1.945f));
      glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);
      fence.drawObject(drawmode);
    }
    model.pop();
  }

  model.push(model.top());
  {
    model.top() = translate(model.top(), vec3(0, 0.25f, 0));
    model.top() = rotate(model.top(), -radians(90.f), vec3(1, 0, 0));
    glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);

    glBindTexture(GL_TEXTURE_2D, groundTexID);
    glUniform1f(shininessID, 0.05f);
    glUniform1i(shadowSourceID, 1);
    ground.drawQuad(drawmode);
    glUniform1f(shininessID, 1.0f);
  }
  model.pop();
}
