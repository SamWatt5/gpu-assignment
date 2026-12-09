// Author: Sam Watts
#pragma once
#include "wrapper_glfw.h"
#include <glm/glm.hpp>
using namespace glm;
#include <vector>

bool load_texture(const char *filename, GLuint &texID, bool bGenMipmaps,
                  bool flip = true);

class object_ldr {
public:
  object_ldr();
  ~object_ldr();

  void loadObject(const char *filename, bool debugPrint);
  void drawObject(int drawmode);

private:
  GLuint positionBufferObject;
  GLuint normalBufferObject;
  GLuint texCoordsObject;

  GLuint attribute_v_coord;
  GLuint attribute_v_normal;
  GLuint attribute_v_texcoord;

  int drawmode;
  GLuint numVertices;
  GLuint numNormals;
  GLint numTexCoords;
  GLuint numPIndexes;
};
