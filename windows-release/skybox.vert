// Author: Sam Watts
// Separate shader for skybox because its not being lit by lights in the scene
#version 420

layout(location = 0) in vec3 position;
layout(location = 3) in vec2 texcoord;

uniform mat4 model, view, projection;

out vec2 TexCoord;

void main() {
  TexCoord = texcoord;
  gl_Position = projection * view * model * vec4(position, 1.0);
}
