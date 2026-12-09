// Author: Sam Watts
// Source file for cow object
#include "cow.h"
#include "obj_loader.h"
#include <iostream>

Cow::Cow() {}

Cow::~Cow() {}

// Make cow - moo
void Cow::makeCow(GLuint texID) {
  cow_model.loadObject("assets/cow.obj", false);
  if (!load_texture("assets/cow2.png", texID, true, true)) {
    std::cout << "Fatal error loading texture: " << std::endl;
    exit(0);
  }
}

// This really should be doing what drawCowModel() is doing
void Cow::drawCow() {}

// Draw cow model (this function i kind of don't need - i dont know why i have
// it tbh)
void Cow::drawCowModel(int drawmode) { cow_model.drawObject(drawmode); }
