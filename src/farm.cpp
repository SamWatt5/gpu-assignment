// Source file for UFO object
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
      // model.top() here is still in the ground's local frame, where the
      // ground's own edges sit at +-0.25 (before the caller's *10 scene
      // scale) - 0.24 puts the fence just inside the back edge, standing on
      // the ground (y=0 in this frame, same height the ground sits at)
      model.top() = translate(model.top(), vec3(pos));
      model.top() = scale(model.top(), vec3(0.03f));
      // the fence model's run isn't exactly along its local z - the posts
      // drift diagonally by about 22 degrees across the mesh - so a clean 90
      // degree turn still leaves it skewed; 68 degrees is what actually
      // squares it up with the ground's edge
      model.top() = rotate(model.top(), radians(68.f + pos.a), vec3(0, 1, 0));
      // recentre: raw mesh spans roughly x:[0,1.7], z:[0,3.89] from one
      // corner, so shift by half each to centre it on its own origin
      model.top() = translate(model.top(), vec3(-0.85f, 0.f, -1.945f));
      glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);
      fence.drawObject(drawmode);
    }
    model.pop();
  }

  model.push(model.top());
  {
    // Undo the quad's own local z=-0.25 offset (it's built off-centre,
    // meant for a camera-facing panel), then lay it flat to make a ground
    // plane - intrinsic to turning a Quad into "the farm's ground", so it
    // lives here rather than in the caller's scene-placement transform
    model.top() = translate(model.top(), vec3(0, 0.25f, 0));
    model.top() = rotate(model.top(), -radians(90.f), vec3(1, 0, 0));
    glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);

    glBindTexture(GL_TEXTURE_2D, groundTexID);
    glUniform1f(shininessID, 0.05f);
    // the ground receives the beam's shadow (e.g. the cow's, within the
    // beam's spot)
    glUniform1i(shadowSourceID, 1);
    ground.drawQuad(drawmode);
    glUniform1f(shininessID, 1.0f);
  }
  model.pop();
}
