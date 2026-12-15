#include "textures.hpp"
#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <stdbool.h>

Texture::Texture(const char* fp, bool flip) {
  if (flip) {
    stbi_set_flip_vertically_on_load(flip);
  }

  int width, height, nrChannels;
  unsigned char* texPixels = stbi_load(fp, &width, &height, &nrChannels, 0);

  glGenTextures(1, &(Texture::texture));
  glBindTexture(GL_TEXTURE_2D, Texture::texture);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  switch (nrChannels) {
    case 3:
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, texPixels);
      break;
    case 4:
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texPixels);
      break;
  }

  glGenerateMipmap(GL_TEXTURE_2D);
  stbi_image_free(texPixels);
}


Texture::Texture() {
}

void Texture::bindTexture(int textureUnit) {
  glActiveTexture(textureUnit);
  glBindTexture(GL_TEXTURE_2D, Texture::texture);
}
