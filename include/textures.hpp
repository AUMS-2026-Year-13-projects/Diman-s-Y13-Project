#ifndef TEXTURES_HPP
#define TEXTURES_HPP

class Texture {
public:
  unsigned int texture;

  Texture(const char* fp, bool flip);
  Texture();

  void bindTexture(int textureUnit);
};
#endif
