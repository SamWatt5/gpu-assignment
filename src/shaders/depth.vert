// Author: Sam Watts
// Depth-only shader that transforms from local to the light's view space
#version 420

layout(location = 0) in vec3 position;

uniform mat4 lightSpaceMatrix;
uniform mat4 model;

void main() { gl_Position = lightSpaceMatrix * model * vec4(position, 1.0); }
