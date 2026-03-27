#version 330 core

flat in int v_TileType;
in vec2 v_TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;

out vec4 FragColor;

//uniform vec3 u_TileColor;
//uniform int u_TileCode;

void main()
{
    switch (v_TileType)
    {
    case 0: // empty
        FragColor = vec4(0.0,0.0,0.0, 1.0);
        break;
    case 1: // wall
        FragColor = vec4(0.0,1.0,0.0, 1.0);
        break;
    case 2: // floor
        FragColor =texture(texture1,v_TexCoord);
        break;
    default:
        FragColor = texture(texture2,v_TexCoord);
        break;
	}
    
}