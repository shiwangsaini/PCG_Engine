#version 330 core

layout(location = 0) in vec2 aPos;
layout (location = 1) in vec2 a_TexCoord;

layout(location = 2) in vec2 a_TilePos;
layout(location = 3) in int a_TileType;

uniform mat4 u_Projection;
//uniform vec4 u_View;

//uniform vec2 u_TilePos;
//uniform vec2 u_Offset;
uniform float u_TileSize;

out vec2 v_TexCoord;
flat out int v_TileType;

void main()
{
    v_TileType = a_TileType;
    vec2 worldPos = (a_TilePos + aPos) * u_TileSize;

    v_TexCoord = a_TexCoord;

    gl_Position = u_Projection * vec4(worldPos,0.0,1.0);
}