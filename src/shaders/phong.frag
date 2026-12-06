// Author: Sam Watts
// Fragment shader for CS51012 assignment doing phong lighting
#version 420

in vec3 N;
in vec4 P;
in vec4 diffuse_colour;
in vec2 ftexcoord;

uniform uint colourmode;
uniform mat4 view;
uniform vec3 moon_direction;
uniform vec3 beam_light_position;
uniform vec3 beam_light_direction;
uniform vec3 beam_colour;
uniform vec3 emissive;
uniform sampler2D texSampler;

out vec4 fragColor;

// made the light calculation a function so it can be used for the moon as well
// as the beam light will also make it so that the beam is clamped to a cone
// shape
vec3 light_calculation(vec3 light_pos, vec3 N, vec4 P, vec4 diffuse_colour,
                       mat4 view, vec3 light_colour) {
  vec4 light_viewspace = view * vec4(light_pos, 1.0);
  vec3 L = normalize(light_viewspace.xyz - P.xyz);

  vec4 diffuse = max(0.0, dot(L, N)) * diffuse_colour;

  vec3 V = normalize(-P.xyz);
  vec3 R = reflect(-L, N);
  vec3 specular = pow(max(dot(R, V), 0.0), 2.0) * vec3(1.0, 1.0, 0.6);

  vec3 coneDir = normalize(mat3(view) * beam_light_direction);
  vec3 lightToFrag = -L;
  float spotCos = dot(lightToFrag, coneDir);

  float cutoff = cos(radians(20.0));
  if (spotCos < cutoff) {
    return vec3(0.0);
  }

  return (diffuse.rgb + specular) * light_colour;
}

vec3 light_calculation_directional(vec3 light_dir, vec3 N, vec4 diffuse_colour,
                                   mat4 view, vec3 light_colour) {
  vec3 L = normalize(mat3(view) * light_dir);

  vec4 diffuse = max(0.0, dot(L, N)) * diffuse_colour;
  vec3 V = normalize(-P.xyz);
  vec3 R = reflect(-L, N);
  vec3 specular = pow(max(dot(R, V), 0.0), 8.0) * vec3(1.0, 1.0, 0.6);

  return (diffuse.rgb + specular) * light_colour;
}
void main() {
  vec3 N_norm = normalize(N);

  // colourmode == 2 means "textured" (set by the app only while drawing the
  // cow model); every other object keeps using the vertex-colour/uniform-green
  // diffuse_colour computed in the vertex shader
  vec4 base_colour = diffuse_colour;
  if (colourmode == 2) {
    base_colour = texture(texSampler, ftexcoord);
  }

  vec4 ambient = base_colour * 0.2;

  // to make sure transparentness works, rgb addition is done separately, then
  // the final colour uses the diffuse colours alpha channel (passed from c++
  // code)
  vec3 rgbColour = ambient.rgb + emissive.rgb +
                   light_calculation_directional(moon_direction, N_norm,
                                                 base_colour, view, vec3(1.0)) +
                   light_calculation(beam_light_position, N_norm, P,
                                     base_colour, view, beam_colour);

  fragColor = vec4(rgbColour, base_colour.a);
}
