#version 330 core

layout(location = 0) in vec2 aPos;
layout (location = 1) in vec2 a_TexCoord;

uniform mat4 u_Projection;
//uniform vec4 u_View;

uniform vec2 u_TilePos;
uniform vec2 u_Offset;
uniform float u_TileSize;

out vec2 v_TexCoord;

void main()
{
    vec2 worldPos = u_TilePos * u_TileSize + aPos * u_TileSize + u_Offset;

    v_TexCoord = a_TexCoord;

    gl_Position = u_Projection * vec4(worldPos,0.0,1.0);
}