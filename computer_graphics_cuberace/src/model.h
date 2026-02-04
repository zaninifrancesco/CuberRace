#pragma once
#include "gl_includes.h"
#include <string>
#include <vector>


struct Model {
  std::vector<float> vertices;
  std::vector<float> normals;
  std::vector<float> texCoords;
  GLuint textureId;
  bool hasTexture;

  Model() : textureId(0), hasTexture(false) {}

  bool load(const std::string &filename);
  bool loadTexture(const std::string &texturePath);
  void draw();
};