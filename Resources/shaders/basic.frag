#version 330 core
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D uAlbedo;
uniform int  uHasAlbedo;
uniform vec3 uTint;
uniform vec3 uLightDir;
uniform vec3 uLightColour;
uniform vec3 uAmbient;

out vec4 color;

void main()
{
    vec3 albedo = uTint;
    if (uHasAlbedo != 0) albedo *= texture(uAlbedo, vUV).rgb;

    float diff = max(dot(normalize(vNormal), -normalize(uLightDir)), 0.0);
    color = vec4(albedo * (uAmbient + uLightColour * diff), 1.0);
}