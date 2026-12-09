// Author: Sam Watts
// Spawner for fog particles
#include "fog_particle.h"
#include "glm/gtc/random.hpp"
#include "wrapper_glfw.h"
#include <filesystem>
#include <iostream>

fog_particle::fog_particle(GLuint number, GLfloat dist, GLfloat sp) {
  numpoints = number;
  maxdist = dist;
  speed = sp;
}

fog_particle::~fog_particle() {
  delete[] colours;
  delete[] vertices;
}

void fog_particle::updateParams(GLfloat dist, GLfloat sp) {
  maxdist = dist;
  speed = sp;
}

void fog_particle::create() {
  vertices = new vec3[numpoints];
  colours = new vec3[numpoints];
  velocity = new vec3[numpoints];

  for (int i = 0; i < numpoints; i++) {
    vertices[i] = ballRand(2.5f);
    // std::cout << vertices[i].x << vertices[i].y << vertices[i].z <<
    // std::endl;
    colours[i] = ballRand(10.f);
    velocity[i] = vec3(0);
  }

  glGenBuffers(1, &vertex_buffer);
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glBufferData(GL_ARRAY_BUFFER, numpoints * sizeof(vec3), vertices,
               GL_DYNAMIC_DRAW);

  glGenBuffers(1, &vertex_buffer);
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glBufferData(GL_ARRAY_BUFFER, numpoints * sizeof(vec3), vertices,
               GL_DYNAMIC_DRAW);
}

void fog_particle::draw() {
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

  glDrawArrays(GL_POINTS, 0, numpoints);
}

void fog_particle::animate() {
  for (int i = 0; i < numpoints; i++) {
    vertices[i] += velocity[i];

    velocity[i] = vec3(ballRand(glm::linearRand(0.0, 0.002)));
  }
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glBufferData(GL_ARRAY_BUFFER, numpoints * sizeof(vec3), vertices,
               GL_DYNAMIC_DRAW);
}
