// Author: Sam Watts
// Separate shader for skybox because its not being lit by the lights in the
// scene
#version 420

in vec2 TexCoord;

uniform sampler2D skyboxTexture;

out vec4 outputColour;

void main() {
  vec4 texcolour = texture(skyboxTexture, TexCoord);
  outputColour = texcolour;
}
