#pragma once

#include <gl.c>
#include <iostream>
#include <fstream>
#include <string>

/*
	Shaders create and compile vertex and fragment shaders, and link them into a shader program.
	shader obj handles the shader program, and provides an interface to bind and unbind the shader.
*/

class Shader 
{
public:
    Shader(const std::string& vertexShader, const std::string& fragmentShader)
            : m_RendererID(CreateShader(vertexShader, fragmentShader)) {}
    ~Shader() { glDeleteProgram(m_RendererID); }

    void Bind() const { glUseProgram(m_RendererID); }
	void Unbind() const { glUseProgram(0); }

private:
	unsigned int m_RendererID;

    unsigned int CompileShader(unsigned int type, const std::string& source);
    unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
};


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