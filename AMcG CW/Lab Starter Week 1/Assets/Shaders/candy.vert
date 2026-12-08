#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec3 aNormal;

layout(location = 0) out vec3 WorldPos;
layout(location = 1) out vec3 WorldNormal;
layout(location = 2) out vec2 TexCoords;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

uniform float u_Time;

void main()
{
    vec3 position = aPosition;

    float bob =
        sin(
            u_Time * 0.6
            + aPosition.x * 5.0)
        * 0.05;

    position.y += bob;

    position.x +=
        sin(
            u_Time +
            aPosition.y * 3.0)
        * 0.01;

    position.z +=
        cos(
            u_Time +
            aPosition.y * 2.5)
        * 0.01;

    vec4 worldPos =
        u_Model *
        vec4(position, 1.0);

    WorldPos = worldPos.xyz;

    WorldNormal =
        mat3(
            transpose(
                inverse(u_Model)))
        * aNormal;

    TexCoords = aTexCoord;

    gl_Position =
        u_Projection *
        u_View *
        worldPos;
}