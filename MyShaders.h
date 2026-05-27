#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

// =========================================================
//  MyShaders  —  loads .vert / .frag from disk, compiles,
//  links into a GL program, and exposes uniform setters.
// =========================================================
class MyShaders
{
public:
    unsigned int ID;  // GL program handle

    // Load and compile shaders from file paths
    MyShaders(const char* vertPath, const char* fragPath);
    ~MyShaders();

    void use() const;

    // Uniform setters
    void setInt  (const std::string& name, int v)          const;
    void setFloat(const std::string& name, float v)        const;
    void setBool (const std::string& name, bool v)         const;
    void setVec2 (const std::string& name, const glm::vec2& v) const;
    void setVec3 (const std::string& name, const glm::vec3& v) const;
    void setVec4 (const std::string& name, const glm::vec4& v) const;
    void setMat4 (const std::string& name, const glm::mat4& v) const;

private:
    static unsigned int compileShader(GLenum type, const std::string& src,
                                      const char* path);
};
