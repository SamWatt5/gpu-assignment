// Author: Sam Watts
// Main file for CS51012 assignment, adapted from code given in the labs
// A scene of a UFO abducting a cow on a field
// For part 2 i will add a ufo model into the cockpit, change the cow model, add
// a star background, and give the moon a texture will also add some decoration
// around the scene, such as a farmhouse, tractor, fences Will also try to give
// the scene some fog/rain so that the beam path can be seen (this might be out
// of scope!)

/* Link to static libraries, could define these as linker inputs in the project
settings instead if you prefer */
#include "fog_particle.h"
#include "tools/example_objects/quad_tex.h"
#include <cstdlib>
#include <map>
#ifdef _DEBUG
#pragma comment(lib, "glfw3D.lib")
#else
#pragma comment(lib, "glfw3.lib")
#endif
#pragma comment(lib, "opengl32.lib")

/* Include the header to the GLFW wrapper class which
also includes the OpenGL extension initialisation*/
#include "wrapper_glfw.h"
#include <iostream>

// We'll use the STD stack class to make our stack or matrices
#include <stack>

/* Include GLM core and matrix extensions*/
#include "glm/gtc/matrix_transform.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

// Include headers for our objects
#include "tools/example_objects/quad_tex.h"
#include "tools/example_objects/sphere.h"
#include "tools/example_objects/sphere_tex.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "cow.h"
#include "farm.h"
#include "ufo.h"

GLuint program; /* Identifier for the shader program */
GLuint skybox_program;
GLuint fog_program;
GLuint depth_program;
GLuint vao; /* Vertex array (Container) object. This is the index of the VAO
               that will be the container for our buffer objects */

GLuint colourmode; /* Index of a uniform to switch the colour mode in the vertex
                      shader I've included this to show you how to pass in an
                      unsigned integer into your vertex shader. */

/* Position and view globals */
GLfloat angle_x, angle_inc_x, x, model_scale, z, y;
GLfloat angle_y, angle_inc_y, angle_z, angle_inc_z;
GLfloat camera_facing_x, camera_facing_y, camera_facing_z;
GLfloat camera_x, camera_y, camera_z;

GLuint drawmode; // Defines drawing mode of sphere as points, lines or filled
                 // polygons
GLuint numlats, numlongs; // Define the resolution of the sphere object

/* Uniforms*/
GLuint modelID, viewID, projectionID, emissiveID;
GLuint skyboxTexID;
GLuint cowTexID;
GLuint alienTexID;
GLuint moonTexID;
GLuint groundTexID;
GLuint fenceTexID;
GLuint beamDepthMapFBO, beamDepthMap;
GLuint colourmodeID;
GLuint shininessID;
GLuint moondirectionID;
GLuint beamlightposID, fogBeamLightPosID;
GLuint beamlightdirID, fogBeamLightDirID;
GLuint beamcolourID, fogBeamColourID;

GLuint depthModelID;

const GLuint SHADOW_WIDTH = 1024;
const GLuint SHADOW_HEIGHT = 1024;

GLuint depthLightSpaceMatrixID;
GLuint mainBeamLightSpaceMatrixID;
GLuint shadowSourceID;

vec3 beam_light_dir;
vec3 beam_colour;

GLuint skyModelID, skyViewID, skyProjectionID;
GLuint fogViewID, fogProjectionID, fogSizeID;
SphereTex skybox(true);

GLfloat scr_width;
GLfloat scr_height;
GLfloat aspect_ratio; /* Aspect ratio of the window defined in the reshape
                         callback*/
GLuint numspherevertices;

/* Global instances of our objects */
SphereTex moon(true);
Ufo ufo;
Cow cow;
object_ldr alien;
Farm farm;

GLfloat ufoSpinSpeed;
GLfloat ufo_spin;
GLfloat cow_spin;
GLfloat cow_spin_speed;

fog_particle *fog_particle_anim;
GLfloat fog_speed;
GLfloat fog_particle_maxdist;
GLfloat fog_size;

vec3 moon_direction;
GLfloat moon_distance;
GLfloat moon_radius;

std::vector<vec4> npc_cow_positions_and_rotation;

std::map<int, bool> keys;

using namespace std;
using namespace glm;

// store dict of keys currently being pressed/held - this means you can hold
// multiple buttons at once
void do_key_checks() {
  if (keys['A'])
    x -= 0.02f;
  if (keys['D'])
    x += 0.02f;
  if (keys['S'])
    z += 0.02f;
  if (keys['W'])
    z -= 0.02f;
  if (keys['1'])
    ufo.setRotationSpeed(0.f);
  if (keys['2'])
    ufo.setRotationSpeed(1.f);
  if (keys['3'])
    ufo.setRotationSpeed(2.f);
  if (keys['4'])
    ufo.setRotationSpeed(4.f);
  if (keys['5'])
    ufo.setRotationSpeed(6.f);

  if (keys[GLFW_KEY_LEFT_CONTROL] or keys[GLFW_KEY_RIGHT_SHIFT])
    y -= 0.005f;
  if (keys[GLFW_KEY_LEFT_SHIFT])
    y += 0.005f;
  if (keys[GLFW_KEY_UP])
    camera_y += 0.05f;
  if (keys[GLFW_KEY_DOWN])
    camera_y -= 0.05f;
  if (keys[GLFW_KEY_LEFT])
    camera_x -= 0.05f;
  if (keys[GLFW_KEY_RIGHT])
    camera_x += 0.05f;
  if (keys[GLFW_KEY_PAGE_UP])
    camera_z += 0.05f;
  if (keys[GLFW_KEY_PAGE_DOWN])
    camera_z -= 0.05f;

  // ijkl moves what the camera looks at, same layout as the arrow keys move
  // the camera itself
  if (keys['I'])
    camera_facing_y += 0.05f;
  if (keys['K'])
    camera_facing_y -= 0.05f;
  if (keys['J'])
    camera_facing_x -= 0.05f;
  if (keys['L'])
    camera_facing_x += 0.05f;
}
void RenderScene(GLuint modelID, bool isDepthPass) {
  stack<mat4> model;
  model.push(mat4(1.0f));

  // Define our transformations that apply to all our objects
  // by modifying the matrix at the top of the stack
  model.top() =
      scale(model.top(), vec3(model_scale, model_scale,
                              model_scale)); // scale equally in all axis
  model.top() =
      rotate(model.top(), -radians(angle_x),
             vec3(1, 0, 0)); // rotating in clockwise direction around x-axis
  model.top() =
      rotate(model.top(), -radians(angle_y),
             vec3(0, 1, 0)); // rotating in clockwise direction around y-axis
  model.top() =
      rotate(model.top(), -radians(angle_z),
             vec3(0, 0, 1)); // rotating in clockwise direction around z-axis

  // Push the current value of the top of the matrix onto the stack
  // I like to add a code block here to emphasise  the section between push and
  // pop This block of code draws the cube
  model.push(model.top());
  {
    // Define the model transformations for the cube
    model.top() = translate(model.top(), vec3(x, y, z));
    model.top() = scale(model.top(), vec3(model_scale / 4.f, model_scale / 4.f,
                                          model_scale / 4.f));
    model.top() = rotate(model.top(), -radians(ufo_spin), vec3(0, 1, 0));

    // Send the model uniform to the currently bound shader,
    glUniformMatrix4fv(modelID, 1, GL_FALSE, &(model.top()[0][0]));

    // UFO receives the beam's shadow
    if (!isDepthPass)
      glUniform1i(shadowSourceID, 1);

    /* Draw our cube*/
    ufo.drawUfo(model, modelID, emissiveID, drawmode);
  }
  model.pop();

  // Draw alien inside ufo cockpit - drawn separately so it doesnt spin (looked
  // bad)
  model.push(model.top());
  {
    model.top() = translate(model.top(), vec3(x, y, z));
    model.top() = scale(model.top(), vec3(model_scale / 4.f, model_scale / 4.f,
                                          model_scale / 4.f));
    model.top() = translate(model.top(), vec3(0, 0.12, 0));
    model.top() = scale(model.top(), vec3(3, 3, 3));
    model.top() = rotate(model.top(), -radians(180.f), vec3(0, 1, 0));
    glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, alienTexID);
    glUniform1ui(colourmodeID, 2);
    // alien rides along with the UFO - receives the beam's shadow
    if (!isDepthPass)
      glUniform1i(shadowSourceID, 1);
    alien.drawObject(drawmode);
    glUniform1ui(colourmodeID, colourmode);
  }
  model.pop();

  // Draw cow in scene, in the beam of the ufo, rotating in all axis by
  // cow_spin_speed
  model.push(model.top());
  {
    model.top() = translate(model.top(), vec3(x, y - 1, z));
    model.top() =
        scale(model.top(),
              vec3(model_scale / 40.f, model_scale / 40.f, model_scale / 40.f));
    model.top() = rotate(model.top(), -radians(cow_spin), vec3(1, 1, 1));

    // i used ai for this line to translate the cows origin to the centre
    // instead of wherever it was before (near its feet i think)
    model.top() = translate(model.top(), vec3(0.f, -7.07f, 1.84f));
    glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);
    // cow.drawCow(model, modelID, drawmode);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, cowTexID);
    glUniform1ui(colourmodeID, 2);
    // the abducted cow receives the beam's shadow
    if (!isDepthPass)
      glUniform1i(shadowSourceID, 1);
    glUniform1f(shininessID, 0.1f);
    cow.drawCowModel(drawmode);
    glUniform1f(shininessID, 1.0f);
    glUniform1ui(colourmodeID, colourmode);
  }
  model.pop();

  for (vec4 pos : npc_cow_positions_and_rotation) {
    model.push(model.top());
    {
      model.top() = translate(model.top(), vec3(pos));
      model.top() =
          scale(model.top(), vec3(model_scale / 40.f, model_scale / 40.f,
                                  model_scale / 40.f));
      model.top() =
          rotate(model.top(), -radians((GLfloat)pos.a), vec3(0, 1, 0));

      model.top() = translate(model.top(), vec3(0.f, 0.f, 1.84f));
      glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);
      // cow.drawCow(model, modelID, drawmode);

      glActiveTexture(GL_TEXTURE1);
      glBindTexture(GL_TEXTURE_2D, cowTexID);
      glUniform1ui(colourmodeID, 2);
      glUniform1f(shininessID, 0.1f);
      cow.drawCowModel(drawmode);
      glUniform1f(shininessID, 1.0f);
      glUniform1ui(colourmodeID, colourmode);
    }
    model.pop();
  }
  // draw the farm (ground + fence) at the bottom of the scene
  // skipped during the depth pass: the ground is a shadow receiver only, it
  // never needs to cast a shadow, and at the moon's grazing angle its huge
  // flat extent was competing with the UFO's own depth values and falsely
  // shadowing it
  if (!isDepthPass) {
    model.push(model.top());
    {
      model.top() = translate(model.top(), vec3(0, -1, 0));
      model.top() = scale(model.top(), vec3(model_scale * 10, model_scale * 10,
                                            model_scale * 10));
      glUniformMatrix4fv(modelID, 1, GL_FALSE, &model.top()[0][0]);

      glActiveTexture(GL_TEXTURE1);
      farm.drawFarm(model, modelID, colourmodeID, shininessID, shadowSourceID,
                    groundTexID, fenceTexID, drawmode);
      glUniform1ui(colourmodeID, colourmode);
    }
    model.pop();
  }
}

mat4 ComputeBeamLightSpaceMatrix() {
  // near/far are distances along the beam's own view direction (straight
  // down from the UFO), not absolute world heights - far needs to reach
  // past the ground no matter how high the UFO currently is
  GLfloat near_plane = 0.1f, far_plane = y + 5.f;
  mat4 lightProjection =
      perspective(radians(50.f), 1.0f, near_plane, far_plane);
  mat4 lightView = lookAt(vec3(x, y, z), vec3(x, y - 1, z), vec3(0, 0, 1));
  return lightProjection * lightView;
}

// depthPass = true before the depth pre-pass (binds depth_program),
// false before the main pass (rebinds program + shadow map texture).
void ConfigureShaderAndMatrices(bool depthPass) {
  mat4 beamLightSpaceMatrix = ComputeBeamLightSpaceMatrix();

  if (depthPass) {
    glUseProgram(depth_program);
    glUniformMatrix4fv(depthLightSpaceMatrixID, 1, GL_FALSE,
                       &beamLightSpaceMatrix[0][0]);
  } else {
    glUseProgram(program);
    glUniformMatrix4fv(mainBeamLightSpaceMatrixID, 1, GL_FALSE,
                       &beamLightSpaceMatrix[0][0]);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, beamDepthMap);
    glActiveTexture(GL_TEXTURE0);
  }
}

// Creates an FBO with only a depth attachment, for the shadow-map depth
// pre-pass.
void CreateDepthFBO(GLuint &fbo, GLuint &depthTex) {
  glGenFramebuffers(1, &fbo);

  glGenTextures(1, &depthTex);
  glBindTexture(GL_TEXTURE_2D, depthTex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH,
               SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
                         depthTex, 0);
  glDrawBuffer(GL_NONE);
  glReadBuffer(GL_NONE);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

/*
This function is called before entering the main rendering loop.
Use it for all your initialisation stuff
*/
void init(GLWrapper *glw) {
  /* Set the object transformation controls to their initial values */
  x = 0;
  y = 0.5f;
  z = 0;
  angle_x = angle_y = angle_z = 0;
  angle_inc_x = angle_inc_y = angle_inc_z = 0;
  model_scale = 1.f;
  aspect_ratio = 1024.f / 768.f; // Initial aspect ratio from window size
                                 // (variables would be better!)
  colourmode = 1; // 0=use colour attrib buffer, 1=colour defined in shaders
  numlats = 80;   // Number of latitudes in our sphere
  numlongs = 80;  // Number of longitudes in our sphere
  camera_facing_x = 0;
  camera_facing_y = 0;
  camera_facing_z = 0;
  camera_x = 0;
  camera_y = 0;
  camera_z = 5;
  ufo_spin = 0;
  cow_spin = 0;
  cow_spin_speed = 0.5f;
  ufoSpinSpeed = ufo.rotationSpeed;
  // Close to the default camera's forward direction (0,0,-1), with a slight
  // upward offset so it reads as "up in the sky" rather than dead ahead -
  // ~11 degrees off-axis, comfortably inside the 15 degree vertical half-FOV
  moon_direction = normalize(vec3(0.2f, 0.2f, -1.0f));
  moon_radius = 2.5f;
  moon_distance = 40.f;

  // ground is only a 5x5 unit square (+-2.5 in x/z for the default
  // model_scale), so keep these comfortably inside that
  npc_cow_positions_and_rotation = {vec4(1.2, -1, 1.0, rand() % 360),
                                    vec4(-1.0, -1, 1.2, rand() % 360),
                                    vec4(-1.2, -1, -0.9, rand() % 360)};

  // Generate index (name) for one vertex array object
  glGenVertexArrays(1, &vao);

  // Create the vertex array object and make it current
  glBindVertexArray(vao);

  glActiveTexture(GL_TEXTURE0);

  // skybox texture generated with https://tkte.ch/night-sky/
  if (!load_texture("assets/night_skybox.png", skyboxTexID, true, false)) {
    cout << "Fatal error loading texture: " << endl;
    exit(0);
  }

  /* Load and build the vertex and fragment shaders */
  try {
    program = glw->LoadShader("phong.vert", "phong.frag");
  } catch (exception &e) {
    cout << "Caught exception: " << e.what() << endl;
    cin.ignore();
    exit(0);
  }

  try {
    skybox_program = glw->LoadShader("skybox.vert", "skybox.frag");
  } catch (exception &e) {
    cout << "Caught exception: " << e.what() << endl;
    cin.ignore();
    exit(0);
  }

  try {
    fog_program = glw->LoadShader("fog.vert", "fog.frag");
  } catch (exception &e) {
    cout << "Caught exception: " << e.what() << endl;
    cin.ignore();
    exit(0);
  }

  try {
    depth_program = glw->LoadShader("depth.vert", "depth.frag");
  } catch (exception &e) {
    cout << "Caught exception: " << e.what() << endl;
    cin.ignore();
    exit(0);
  }

  skyModelID = glGetUniformLocation(skybox_program, "model");
  skyViewID = glGetUniformLocation(skybox_program, "view");
  skyProjectionID = glGetUniformLocation(skybox_program, "projection");

  fogViewID = glGetUniformLocation(fog_program, "view");
  fogProjectionID = glGetUniformLocation(fog_program, "projection");
  fogSizeID = glGetUniformLocation(fog_program, "size");
  fogBeamLightPosID = glGetUniformLocation(fog_program, "beam_light_position");
  fogBeamLightDirID = glGetUniformLocation(fog_program, "beam_light_direction");
  fogBeamColourID = glGetUniformLocation(fog_program, "beam_colour");

  glUseProgram(skybox_program);

  int skyboxTexLoc = glGetUniformLocation(skybox_program, "skyboxTexture");
  if (skyboxTexLoc >= 0)
    glUniform1i(skyboxTexLoc, 0);
  glUseProgram(0);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  /* Define uniforms to send to vertex shader */
  modelID = glGetUniformLocation(program, "model");
  colourmodeID = glGetUniformLocation(program, "colourmode");
  viewID = glGetUniformLocation(program, "view");
  projectionID = glGetUniformLocation(program, "projection");
  moondirectionID = glGetUniformLocation(program, "moon_direction");
  emissiveID = glGetUniformLocation(program, "emissive");
  beamlightposID = glGetUniformLocation(program, "beam_light_position");
  beamlightdirID = glGetUniformLocation(program, "beam_light_direction");
  beamcolourID = glGetUniformLocation(program, "beam_colour");
  shininessID = glGetUniformLocation(program, "shininess");

  depthLightSpaceMatrixID =
      glGetUniformLocation(depth_program, "lightSpaceMatrix");
  depthModelID = glGetUniformLocation(depth_program, "model");
  mainBeamLightSpaceMatrixID =
      glGetUniformLocation(program, "beamLightSpaceMatrix");
  shadowSourceID = glGetUniformLocation(program, "shadowSource");

  int texSamplerLoc = glGetUniformLocation(program, "texSampler");
  int shadowMapBeamLoc = glGetUniformLocation(program, "shadowMapBeam");
  glUseProgram(program);
  if (texSamplerLoc >= 0)
    glUniform1i(texSamplerLoc, 1); // matches GL_TEXTURE1 used for the cow
  if (shadowMapBeamLoc >= 0)
    glUniform1i(shadowMapBeamLoc,
                3); // dedicated GL_TEXTURE3 for the beam's shadow map
  glUseProgram(0);

  beam_colour = vec3(0.3f, 1.0f, 0.5f);

  glGenTextures(1, &groundTexID);
  glGenTextures(1, &fenceTexID);
  glActiveTexture(GL_TEXTURE1);
  farm.makeFarm(groundTexID, fenceTexID);
  glActiveTexture(GL_TEXTURE0);

  // cow.makeCow(numlats, numlongs);

  // Give the cow its own texture object/unit so loading it doesn't clobber
  // the skybox's texture, which lives in the default (id 0) texture object
  glGenTextures(1, &cowTexID);
  glActiveTexture(GL_TEXTURE1);
  cow.makeCow(cowTexID);
  glActiveTexture(GL_TEXTURE0);

  ufo.makeUfo(numlats, numlongs, 8);

  glGenTextures(1, &alienTexID);
  glActiveTexture(GL_TEXTURE1);
  alien.loadObject("assets/alien.obj", false);
  if (!load_texture("assets/alien.png", alienTexID, true, true)) {
    cout << "Fatal error loading texture: " << endl;
    exit(0);
  }
  glActiveTexture(GL_TEXTURE0);

  moon.makeSphere(numlats, numlongs);

  glGenTextures(1, &moonTexID);
  glActiveTexture(GL_TEXTURE1);
  if (!load_texture("assets/moon.jpg", moonTexID, true, true)) {
    cout << "Fatal error loading texture: " << endl;
    exit(0);
  }
  glActiveTexture(GL_TEXTURE0);

  skybox.makeSphere(numlats, numlongs);

  CreateDepthFBO(beamDepthMapFBO, beamDepthMap);

  fog_speed = 1.f;
  fog_particle_maxdist = 1.f;
  fog_particle_anim = new fog_particle(10000, fog_particle_maxdist, fog_speed);
  fog_particle_anim->create();
  fog_size = 50;
  glEnable(GL_PROGRAM_POINT_SIZE);
}

/* Called to update the display. Note that this function is called in the event
loop in the wrapper class because we registered display as a callback function
*/
void display() {
  do_key_checks();
  ufoSpinSpeed = ufo.rotationSpeed;

  /* Define the background colour */
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  /* Clear the colour and frame buffers */
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  /* Enable depth test  */
  glEnable(GL_DEPTH_TEST);

  glUseProgram(skybox_program);

  // Projection matrix : 30° Field of View, 4:3 ratio, display range : 0.1 unit
  // <-> 100 units
  mat4 projection = perspective(radians(30.0f), aspect_ratio, 0.1f, 100.0f);

  vec3 beam_light_pos = vec3(x, y, z);
  vec3 beam_light_dir = vec3(0, -1, 0);

  // i got this maths from https://learnopengl.com/Getting-started/Camera but
  // adapted it to the project
  float camX = sin(camera_x) * camera_z;
  float camZ = cos(camera_x) * camera_z;

  // Camera matrix
  mat4 view =
      lookAt(vec3(camX, camera_y,
                  camZ), // Camera is at (camX, camY, camZ), in World Space
             vec3(camera_facing_x, camera_facing_y,
                  camera_facing_z), // and looks at the origin
             vec3(0, 1, 0) // Head is up (set to 0,-1,0 to look upside-down)
      );

  stack<mat4> sky_model;
  sky_model.push(translate(mat4(1.f), vec3(camX, camera_y, camZ)));

  sky_model.push(sky_model.top());
  {
    sky_model.top() = scale(sky_model.top(), vec3(50.f));
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, skyboxTexID);

    glUniformMatrix4fv(skyModelID, 1, GL_FALSE, &sky_model.top()[0][0]);
    glUniformMatrix4fv(skyViewID, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(skyProjectionID, 1, GL_FALSE, &projection[0][0]);

    skybox.drawSphere(drawmode);
  }
  sky_model.pop();
  glUseProgram(program);

  glUniform1ui(colourmodeID, colourmode);
  glUniformMatrix4fv(viewID, 1, GL_FALSE, &view[0][0]);
  glUniformMatrix4fv(projectionID, 1, GL_FALSE, &projection[0][0]);
  glUniform3fv(moondirectionID, 1, &moon_direction[0]);
  glUniform3fv(beamlightposID, 1, &beam_light_pos[0]);
  glUniform3fv(beamlightdirID, 1, &beam_light_dir[0]);
  glUniform3fv(beamcolourID, 1, &beam_colour[0]);
  glUniform1f(shininessID, 1.0f);

  // Draw moon in the shared sky_model stack, locked to the camera
  sky_model.push(sky_model.top());
  {
    sky_model.top() =
        translate(sky_model.top(), moon_direction * moon_distance);
    sky_model.top() = scale(sky_model.top(), vec3(moon_radius));

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, moonTexID);

    glUniformMatrix4fv(modelID, 1, GL_FALSE, &sky_model.top()[0][0]);
    glUniform3fv(emissiveID, 1, &vec3(0.6f)[0]);

    glUniform1ui(colourmodeID, 2);
    // the moon itself is emissive and shouldn't be shadowed by anything
    glUniform1i(shadowSourceID, 0);
    moon.drawSphere(drawmode);
    glUniform1ui(colourmodeID, colourmode);
  }
  sky_model.pop();

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Shadow mapping technique comes from
  // https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping
  // Single shadow map from the beam (perspective) - the moon's shadow was
  // dropped, its grazing angle made it barely visible against the ambient
  // term anyway. shadowSource, set per-object in RenderScene, picks whether
  // an object receives it at all.

  // Render beam's depth map
  glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
  glBindFramebuffer(GL_FRAMEBUFFER, beamDepthMapFBO);
  glClear(GL_DEPTH_BUFFER_BIT);
  ConfigureShaderAndMatrices(true);
  RenderScene(depthModelID, true);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  // Render scene with shadow mapping
  glViewport(0, 0, scr_width, scr_height);
  ConfigureShaderAndMatrices(false);
  RenderScene(modelID, false);

  glUseProgram(fog_program);
  glUniform1f(fogSizeID, fog_size);
  glUniformMatrix4fv(fogViewID, 1, GL_FALSE, &view[0][0]);
  glUniformMatrix4fv(fogProjectionID, 1, GL_FALSE, &projection[0][0]);
  glUniform3fv(fogBeamLightPosID, 1, &beam_light_pos[0]);
  glUniform3fv(fogBeamLightDirID, 1, &beam_light_dir[0]);
  glUniform3fv(fogBeamColourID, 1, &beam_colour[0]);

  glDepthMask(GL_FALSE);
  fog_particle_anim->draw();
  fog_particle_anim->animate();
  glDepthMask(GL_TRUE);

  glDisableVertexAttribArray(0);
  glUseProgram(0);

  /* Modify our animation variables */
  angle_x += angle_inc_x;
  angle_y += angle_inc_y;
  angle_z += angle_inc_z;
  ufo_spin += ufoSpinSpeed;
  cow_spin += cow_spin_speed;
}

/* Called whenever the window is resized. The new window size is given, in
 * pixels. */
static void reshape(GLFWwindow *window, int w, int h) {
  glViewport(0, 0, (GLsizei)w, (GLsizei)h);
  scr_width = w;
  scr_height = h;

  // Store aspect ratio to use for our perspective projection
  aspect_ratio = float(w) / float(h);
}

/* change view angle, exit upon ESC */
static void keyCallback(GLFWwindow *window, int key, int s, int action,
                        int mods) {
  /* Enable this call if you want to disable key responses to a held down key*/
  // if (action != GLFW_PRESS) return;

  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    glfwSetWindowShouldClose(window, GL_TRUE);

  // Found this better way to do key presses storing a dict of keys currently
  // pressed instead of checking each key in this function
  if (action == GLFW_PRESS)
    keys[key] = true;
  else if (action == GLFW_RELEASE)
    keys[key] = false;

  if (key == 'M' && action != GLFW_PRESS)
    colourmode = !colourmode;

  /* Cycle between drawing vertices, mesh and filled polygons */
  if (key == ',' && action != GLFW_PRESS) {
    drawmode++;
    if (drawmode > 2)
      drawmode = 0;
  }
}

/* Entry point of program */
int main(int argc, char *argv[]) {
  GLWrapper *glw = new GLWrapper(1024, 768, "Lab3 start example");
  ;

  // glad: load all OpenGL function pointers
  // ---------------------------------------
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    cout << "Failed to initialize GLAD. Exiting." << endl;
    return -1;
  }

  // Register the callback functions
  glw->setRenderer(display);
  glw->setKeyCallback(keyCallback);
  glw->setReshapeCallback(reshape);

  /* Output the OpenGL vendor and version */
  glw->DisplayVersion();

  init(glw);

  glw->eventLoop();

  delete (glw);
  return 0;
}
