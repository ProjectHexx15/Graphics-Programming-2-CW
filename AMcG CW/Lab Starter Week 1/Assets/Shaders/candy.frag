#version 450 core

layout(location = 0) in vec3 WorldPos;
layout(location = 1) in vec3 WorldNormal;
layout(location = 2) in vec2 TexCoords;

out vec4 FragColor;

uniform sampler2D u_Texture;

uniform vec3 u_CameraPos;

uniform float u_Time;

void main()
{
    vec3 N = normalize(WorldNormal);

    vec3 V =
        normalize(
            u_CameraPos - WorldPos);

    vec3 L =
        normalize(
            vec3(
                1.0,
                1.0,
                0.5));

    float lighting =
        max(dot(N, L), 0.0);

    lighting =
        smoothstep(
            0.0,
            1.0,
            lighting);

    vec2 wobble =
        vec2(
            sin(
                WorldPos.x * 8.0
                + u_Time),

            cos(
                WorldPos.z * 8.0
                + u_Time))
        * 0.01;

    vec3 colour =
        texture(
            u_Texture,
            TexCoords + wobble)
        .rgb;

    colour =
        mix(
            colour,
            vec3(
                1.0,
                0.92,
                0.96),
            0.25);

    colour *=
        mix(
            0.8,
            1.0,
            lighting);

    float rim =
        pow(
            1.0 -
            max(dot(N, V), 0.0),
            4.0);

    vec3 sparkle =
        vec3(
            1.0,
            0.95,
            1.0)
        * rim
        * 0.35;

    colour += sparkle;

    colour +=
        vec3(
            0.08,
            0.05,
            0.10);

    FragColor =
        vec4(colour, 1.0);
}