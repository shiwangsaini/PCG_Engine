#version 330 core

out vec4 FragColor;

//uniform vec3 u_TileColor;
uniform int u_TileCode;

void main()
{
    switch (u_TileCode)
    {
    case 0: // empty
        FragColor = vec4(0.0,0.0,1.0, 1.0);
        break;
    case 1: // wall
        FragColor = vec4(0.0,1.0,0.0, 1.0);
        break;
    case 2: // floor
        FragColor = vec4(1.0,0.0,0.0, 1.0);
        break;
    default:
        FragColor = vec4(0.0,0.0,0.0, 1.0);
        break;
	}
    
}