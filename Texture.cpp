#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Texture.h"
#include <iostream>
#include <vector>
#include <cstring>

Texture::Texture() : ID(0), width(0), height(0) {}

Texture::~Texture()
{
    if (ID) glDeleteTextures(1, &ID);
}

// -------------------------------------------------------
//  Upload raw pixel data to GPU
// -------------------------------------------------------
void Texture::upload(unsigned char* data, int w, int h, int channels,
                     bool repeat)
{
    if (ID) glDeleteTextures(1, &ID);
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    GLenum fmt = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0,
                 fmt, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    int wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    width = w; height = h;
}

// -------------------------------------------------------
//  Load image file from disk using stb_image
//  Supports PNG, JPG, BMP, TGA…
// -------------------------------------------------------
bool Texture::loadFromFile(const std::string& path, bool repeat)
{
    stbi_set_flip_vertically_on_load(1); // OpenGL expects bottom-left origin
    int w, h, ch;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 0);
    if (!data) {
        std::cerr << "[Texture] Cannot load: " << path << "\n";
        return false;
    }
    upload(data, w, h, ch, repeat);
    stbi_image_free(data);
    std::cout << "[Texture] Loaded: " << path
              << "  (" << w << "x" << h << ", " << ch << "ch)\n";
    return true;
}

// -------------------------------------------------------
//  Bind texture to a given texture unit
// -------------------------------------------------------
void Texture::bind(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, ID);
}
