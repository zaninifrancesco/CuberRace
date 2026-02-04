#define TINYOBJLOADER_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "model.h"
#include "stb_image.h"
#include "tiny_obj_loader.h"
#include <iostream>


bool Model::load(const std::string &filename) {
  tinyobj::attrib_t attrib;
  std::vector<tinyobj::shape_t> shapes;
  std::vector<tinyobj::material_t> materials;
  std::string warn, err;

  // Estrai la directory del file per i materiali
  std::string baseDir = "";
  size_t lastSlash = filename.find_last_of("/\\");
  if (lastSlash != std::string::npos) {
    baseDir = filename.substr(0, lastSlash + 1);
  }

  if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err,
                        filename.c_str(), baseDir.c_str())) {
    std::cerr << "Errore caricamento modello: " << filename << " -> " << warn
              << err << std::endl;
    return false;
  }

  vertices.clear();
  normals.clear();
  texCoords.clear();

  for (const auto &shape : shapes) {
    for (const auto &index : shape.mesh.indices) {
      vertices.push_back(attrib.vertices[3 * index.vertex_index + 0]);
      vertices.push_back(attrib.vertices[3 * index.vertex_index + 1]);
      vertices.push_back(attrib.vertices[3 * index.vertex_index + 2]);

      if (!attrib.normals.empty() && index.normal_index >= 0) {
        normals.push_back(attrib.normals[3 * index.normal_index + 0]);
        normals.push_back(attrib.normals[3 * index.normal_index + 1]);
        normals.push_back(attrib.normals[3 * index.normal_index + 2]);
      }

      // Coordinate texture
      if (!attrib.texcoords.empty() && index.texcoord_index >= 0) {
        texCoords.push_back(attrib.texcoords[2 * index.texcoord_index + 0]);
        texCoords.push_back(
            1.0f - attrib.texcoords[2 * index.texcoord_index + 1]); // Flip Y
      }
    }
  }

  if (normals.empty() && !vertices.empty()) {
    normals.resize(vertices.size());
    for (size_t i = 0; i < vertices.size() / 3; ++i) {
      normals[i * 3 + 0] = 0.0f;
      normals[i * 3 + 1] = 1.0f;
      normals[i * 3 + 2] = 0.0f;
    }
  }

  // Carica la texture se disponibile nei materiali
  if (!materials.empty() && !materials[0].diffuse_texname.empty()) {
    std::string texPath = baseDir + materials[0].diffuse_texname;
    loadTexture(texPath);
  }

  std::cout << "Modello caricato: " << filename
            << ", Vertici: " << vertices.size() / 3
            << ", UV: " << (texCoords.empty() ? "NO" : "SI")
            << ", Texture: " << (hasTexture ? "SI" : "NO") << std::endl;
  return true;
}

bool Model::loadTexture(const std::string &texturePath) {
  int width, height, channels;
  unsigned char *data =
      stbi_load(texturePath.c_str(), &width, &height, &channels, 4);

  if (!data) {
    std::cerr << "Errore caricamento texture: " << texturePath << std::endl;
    return false;
  }

  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);

  stbi_image_free(data);
  hasTexture = true;

  std::cout << "Texture caricata: " << texturePath << " (" << width << "x"
            << height << ")" << std::endl;
  return true;
}

void Model::draw() {
  if (vertices.empty())
    return;

  // Abilita texture se disponibile
  if (hasTexture && !texCoords.empty()) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glTexCoordPointer(2, GL_FLOAT, 0, texCoords.data());
    glColor3f(1.0f, 1.0f, 1.0f); // Bianco per non alterare la texture
  }

  glEnableClientState(GL_VERTEX_ARRAY);
  glVertexPointer(3, GL_FLOAT, 0, vertices.data());

  if (!normals.empty()) {
    glEnableClientState(GL_NORMAL_ARRAY);
    glNormalPointer(GL_FLOAT, 0, normals.data());
  }

  glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(vertices.size() / 3));

  glDisableClientState(GL_VERTEX_ARRAY);
  if (!normals.empty()) {
    glDisableClientState(GL_NORMAL_ARRAY);
  }

  if (hasTexture && !texCoords.empty()) {
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisable(GL_TEXTURE_2D);
  }
}