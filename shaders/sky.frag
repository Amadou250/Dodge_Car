#version 330 core

// ============================================================
//  Sky Fragment Shader  —  gradient sky background
// ============================================================

in  vec2 TexCoord;
out vec4 FragColor;

void main()
{
    // Gradient from horizon (light blue) to zenith (deep blue)
    vec3 horizon = vec3(0.78, 0.88, 0.97);
    vec3 zenith  = vec3(0.25, 0.50, 0.82);
    vec3 sky     = mix(horizon, zenith, pow(TexCoord.y, 0.6));
    FragColor    = vec4(sky, 1.0);
}
