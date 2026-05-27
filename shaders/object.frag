#version 330 core

// ============================================================
//  Fragment Shader  —  Dodge Cars
//  Phong lighting: ambient + diffuse + specular
//  Supports: plain color mode OR texture mode
// ============================================================

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

// --- Lighting ---
uniform vec3  lightDir;       // direction FROM the light source
uniform vec3  lightColor;     // RGB light color (usually white)
uniform vec3  viewPos;        // camera world position (for specular)
uniform float ambientStr;     // ambient intensity (0.0 - 1.0)
uniform float specularStr;    // specular intensity (0.0 - 1.0)
uniform float shininess;      // shininess exponent

// --- Material ---
uniform vec3      objectColor;  // used when useTexture == 0
uniform int       useTexture;   // 0 = color, 1 = texture
uniform sampler2D tex;          // diffuse texture sampler
uniform float     alpha;        // transparency (1.0 = opaque)

// --- Fog ---
uniform float fogNear;
uniform float fogFar;
uniform vec3  fogColor;

void main()
{
    // ---- Base color ----
    vec3 baseColor;
    if (useTexture == 1)
        baseColor = texture(tex, TexCoord).rgb;
    else
        baseColor = objectColor;

    // ---- Ambient ----
    vec3 ambient = ambientStr * lightColor * baseColor;

    // ---- Diffuse (Lambertian) ----
    vec3 norm   = normalize(Normal);
    vec3 lDir   = normalize(-lightDir);
    float diff  = max(dot(norm, lDir), 0.0);
    vec3 diffuse = diff * lightColor * baseColor;

    // ---- Specular (Phong reflection) ----
    vec3 viewDir    = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(lightDir, norm);
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular   = specularStr * spec * lightColor;

    // ---- Combine Phong components ----
    vec3 result = ambient + diffuse + specular;

    // ---- Linear fog ----
    float dist    = length(FragPos - viewPos);
    float fogFact = clamp((dist - fogNear) / (fogFar - fogNear), 0.0, 1.0);
    result        = mix(result, fogColor, fogFact);

    FragColor = vec4(result, alpha);
}
