#version 420
in vec4 P;
in vec4 diffuse_colour;
out vec4 outputColour;

uniform mat4 view;
uniform vec3 beam_light_position;
uniform vec3 beam_light_direction;
uniform vec3 beam_colour;

void main() {
  vec2 centered = gl_PointCoord - vec2(0.5);

  vec2 coord = gl_PointCoord * 2.0 - 1.0;
  float r2 = dot(coord, coord);
  if (r2 > 1.0)
    discard;
  vec3 N = normalize(vec3(coord, sqrt(1.0 - r2)));

  vec4 beam_viewspace = view * vec4(beam_light_position, 1.0);
  vec3 beamL = normalize(beam_viewspace.xyz - P.xyz);

  vec3 coneDir = normalize(mat3(view) * beam_light_direction);
  vec3 lightToFrag = -beamL;
  float spotCos = dot(lightToFrag, coneDir);

  float cutoff = cos(radians(20.0));
  float spotFactor = smoothstep(cutoff - 0.05, cutoff, spotCos);

  float lightAmount = spotFactor;

  // Flat ambient "moonlight" floor - always visible regardless of camera
  // orientation, rather than tied to moon_direction via the fake normal.
  // The beam is the only thing that adds real directional colour on top.
  vec3 litColour = diffuse_colour.rgb * (0.3 + lightAmount * beam_colour);

  float dist = length(centered) * 2;
  float alphaBoost = lightAmount * 0.03;
  float falloff = (1.0 - dist * dist) * (0.05 + alphaBoost);

  outputColour = vec4(litColour, falloff);
  // outputColour = vec4(lightAmount, 0, 0, 0.2);
}
