#include "MyShaders.h"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

// -------------------------------------------------------
static std::string readFile(const char* path)
{
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "[MyShaders] Cannot open: " << path << "\n";
        return "";
    }
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// -------------------------------------------------------
unsigned int MyShaders::compileShader(GLenum type, const std::string& src,
                                      const char* path)
{
    unsigned int id = glCreateShader(type);
    const char*  c  = src.c_str();
    glShaderSource(id, 1, &c, nullptr);
    glCompileShader(id);

    int  ok; char log[512];
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(id, 512, nullptr, log);
        std::cerr << "[MyShaders] Compile error (" << path << "):\n" << log << "\n";
    }
    return id;
}

// -------------------------------------------------------
MyShaders::MyShaders(const char* vertPath, const char* fragPath)
{
    std::string vsStr = readFile(vertPath);
    std::string fsStr = readFile(fragPath);

    unsigned int vs = compileShader(GL_VERTEX_SHADER,   vsStr, vertPath);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fsStr, fragPath);

    ID = glCreateProgram();
    glAttachShader(ID, vs);
    glAttachShader(ID, fs);
    glLinkProgram(ID);

    int  ok; char log[512];
    glGetProgramiv(ID, GL_LINK_STATUS, &ok);
    if (!ok) {
        glGetProgramInfoLog(ID, 512, nullptr, log);
        std::cerr << "[MyShaders] Link error:\n" << log << "\n";
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
}

MyShaders::~MyShaders() { glDeleteProgram(ID); }

void MyShaders::use() const { glUseProgram(ID); }

void MyShaders::setInt  (const std::string& n, int v)          const { glUniform1i (glGetUniformLocation(ID, n.c_str()), v); }
void MyShaders::setFloat(const std::string& n, float v)        const { glUniform1f (glGetUniformLocation(ID, n.c_str()), v); }
void MyShaders::setBool (const std::string& n, bool v)         const { glUniform1i (glGetUniformLocation(ID, n.c_str()), (int)v); }
void MyShaders::setVec2 (const std::string& n, const glm::vec2& v) const { glUniform2fv(glGetUniformLocation(ID, n.c_str()), 1, glm::value_ptr(v)); }
void MyShaders::setVec3 (const std::string& n, const glm::vec3& v) const { glUniform3fv(glGetUniformLocation(ID, n.c_str()), 1, glm::value_ptr(v)); }
void MyShaders::setVec4 (const std::string& n, const glm::vec4& v) const { glUniform4fv(glGetUniformLocation(ID, n.c_str()), 1, glm::value_ptr(v)); }
void MyShaders::setMat4 (const std::string& n, const glm::mat4& v) const { glUniformMatrix4fv(glGetUniformLocation(ID, n.c_str()), 1, GL_FALSE, glm::value_ptr(v)); }
