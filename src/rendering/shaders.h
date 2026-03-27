#pragma once

#include <glad/gl.h>
#include <string>
#include <core\Tile.h>

/*
	Shaders create and compile vertex and fragment shaders, and link them into a shader program.
	shader obj handles the shader program, and provides an interface to bind and unbind the shader.
*/

class Shader 
{
public:
    Shader(){}
    ~Shader();

	void init(const std::string& vertexShader, const std::string& fragmentShader);
	unsigned int createTexture(const char* texturePath);
    void Bind() const;
    void Unbind() const;

    void setUniformMat4(const std::string& name, const glm::mat4& value);
	void setVec2(const std::string& name, const glm::vec2& value);
	void setVec3(const std::string& name, const glm::vec3& value);
	void setFloat(const std::string& name, float value);
	void setInt(const std::string& name, int value);

	void setTileColor(const std::string& name, const int tileCode);

	int getUniformLocation(const std::string& name) const;

	unsigned int m_RendererID;
private:

    unsigned int CompileShader(unsigned int type, const std::string& source);
    unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
};

