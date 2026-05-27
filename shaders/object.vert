#version 330 core

// ============================================================
//  Vertex Shader  —  Dodge Cars
//  Computes: clip-space position, world-space lighting inputs
// ============================================================

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

void main()
{
    // World-space position for lighting
    FragPos = vec3(model * vec4(aPos, 1.0));

    // Normal matrix compensates for non-uniform scaling
    Normal = mat3(transpose(inverse(model))) * aNormal;

    // Pass UV coordinates to fragment shader
    TexCoord = aTexCoord;

    // Final clip-space position
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
