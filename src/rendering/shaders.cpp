#include "shaders.h"

#include <iostream>
#include <fstream>
#include <gtc/type_ptr.hpp>


#define STB_IMAGE_IMPLEMENTATION
#include "GLFW\stb_image.h"

Shader::~Shader()
{
    glDeleteProgram(m_RendererID);
}

void Shader::init(const std::string& vertexShader, const std::string& fragmentShader)
{
    m_RendererID = CreateShader(vertexShader, fragmentShader);
}

unsigned int Shader::createTexture(const char* texturePath)
{
	unsigned int textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
	return textureID;
}

void Shader::Bind() const
{ glUseProgram(m_RendererID); }

void Shader::Unbind() const
{ glUseProgram(0); }

// set uniform 1f takes in the name of the uniform and the value, and sets the uniform in the shader program.
void Shader::setUniformMat4(const std::string& name, const glm::mat4& value)
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value)); // set the uniform value in the shader program
}

void Shader::setVec2(const std::string& name, const glm::vec2& value)
{
	glUniform2f(getUniformLocation(name), value.x, value.y); // set the uniform value in the shader program
}

void Shader::setVec3(const std::string& name, const glm::vec3& value)
{
	glUniform3f(getUniformLocation(name), value.x, value.y, value.z); // set the uniform value in the shader program
}

void Shader::setFloat(const std::string& name, float value)
{
	glUniform1f(getUniformLocation(name), value); // set the uniform value in the shader program
}

void Shader::setInt(const std::string& name, int value)
{
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setTileColor(const std::string& name, int tileCode)
{
    glUniform1i(getUniformLocation(name), tileCode);
}

// get uniform location takes in the name of the uniform and returns the location of the uniform in the shader program.
int Shader::getUniformLocation(const std::string& name) const
{
    int location = glGetUniformLocation(m_RendererID, name.c_str()); // get the location of the uniform in the shader program
    if (location == -1)
		std::cout << "Warning : uniform '" << name << "' doesn't exist!" << std::endl;
	else return location;
}

/*
    compile shader takes in the type of shader (vertex or fragment) and the source code, and compiles the shader.
*/
unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
{

    std::ifstream shader_file(source);
    std::string shader_read;

    std::getline(shader_file, shader_read, '\0');

    unsigned int id = glCreateShader(type);
    const char* src = shader_read.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    // check for compilation errors
    int res;
    glGetShaderiv(id, GL_COMPILE_STATUS, &res);
    if (res == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = new char(length);

        glGetShaderInfoLog(id, length, &length, message);
        std::cout << "Failed to compile Shader : " << (type == GL_VERTEX_SHADER ? "Vertex : " : "Fragment : ") << message << std::endl;
        glDeleteShader(id);

        delete(message);
    }

    return id;
}

/*
    create shader takes in the vertex and fragment shader source code, compiles them, and links them into a shader program.
*/
unsigned int Shader::CreateShader(const std::string& vertexShader, const std::string& fragmentShader)
{
    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

    glAttachShader(program, vs);    // attach the vertex shader to the program
    glAttachShader(program, fs);    // attach the fragment shader to the program
    glLinkProgram(program);         // link the program
    glValidateProgram(program);     // validate the program

    // delete the shaders after linking them into the program, as they are no longer needed
    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}