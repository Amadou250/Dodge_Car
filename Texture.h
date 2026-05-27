#pragma once
#include <glad/glad.h>
#include <string>

// =========================================================
//  Texture  —  loads PNG/JPG/BMP from disk using stb_image
//  All texture files live in the textures/ folder.
// =========================================================
class Texture
{
public:
    unsigned int ID;
    int width, height;

    Texture();
    ~Texture();

    // Load PNG/JPG/BMP from path (e.g. "textures/road.png")
    bool loadFromFile(const std::string& path, bool repeat = true);

    // Bind to texture unit (0 = GL_TEXTURE0, etc.)
    void bind(unsigned int unit = 0) const;

private:
    void upload(unsigned char* data, int w, int h, int channels, bool repeat);
};
