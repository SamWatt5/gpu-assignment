// Renders and lights the fog particles - grey circular sprites, brightened
// and tinted by the UFO beam's colour when caught in its cone
#version 420

in vec4 P;
in vec4 diffuse_colour;
out vec4 outputColour;

uniform mat4 view;
uniform vec3 beam_light_position;
uniform vec3 beam_light_direction;
uniform vec3 beam_colour;

void main() {
  // treat the point sprite as a circle
  vec2 coord = gl_PointCoord * 2.0 - 1.0;
  float r2 = dot(coord, coord);
  if (r2 > 1.0)
    discard;

  vec4 beam_viewspace = view * vec4(beam_light_position, 1.0);
  vec3 beamL = normalize(beam_viewspace.xyz - P.xyz);

  vec3 coneDir = normalize(mat3(view) * beam_light_direction);
  vec3 lightToFrag = -beamL;
  float spotCos = dot(lightToFrag, coneDir);

  float cutoff = cos(radians(20.0));
  float spotFactor = smoothstep(cutoff - 0.05, cutoff, spotCos);

  // grey by default, brightened and tinted by the beam's colour when caught
  // in its cone
  vec3 litColour = diffuse_colour.rgb * (0.3 + spotFactor * beam_colour);

  float falloff = 1.0 - r2;
  float alphaBoost = spotFactor * 0.03;
  outputColour = vec4(litColour, falloff * (0.05 + alphaBoost));
}
