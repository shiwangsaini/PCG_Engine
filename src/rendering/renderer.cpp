#include "renderer.h"

#include "core/Tile.h"

/*
* Renderer class handles rendering of the dungeon. It sets up the shader, projection matrix, and vertex data for rendering tiles.
*/
Renderer::Renderer(GLFWwindow* window,int width, int height) : m_width(width), m_height(height)
{

    std::string vertex = "src/rendering/shaderFiles/vertex.shader";
    std::string fragment = "src/rendering/shaderFiles/fragment.shader";

    m_shader.init(vertex, fragment);

    m_shader.Bind();

    ////buffer data
    float vertices[] = {
        // positions   // tex coords
        1.0f, 1.0f,    1.0f, 1.0f,
        0.0f, 1.0f,    0.0f, 1.0f,
        0.0f, 0.0f,    0.0f, 0.0f,
        1.0f, 0.0f,    1.0f, 0.0f
    };

    unsigned int indices[] = {
    0, 1, 2,
    2, 3, 0
    };

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    ////vertex_buffer
    unsigned int buffer;
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    unsigned int index_buffer;
    glGenBuffers(1, &index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    ////verex attribute
    // position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // texture coords
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

   
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_shader.createTexture("src/utils/assets/floor.jpg"));
	m_shader.setInt("texture1", 0);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_shader.createTexture("src/utils/assets/corridor.jpg"));
	m_shader.setInt("texture2", 1);
}

// unbind shader on destruction
Renderer::~Renderer()
{
    m_shader.Unbind();
}


// render function iterates through the dungeon tiles and renders them based on their type (wall or floor).
void Renderer::setDungeon(const int width, const int height)
{
	m_dungeon = Dungeon(width, height);
    setVAO();

}

void Renderer::drawDungeon()
{

    m_shader.setFloat("u_TileSize", m_dungeon.m_tilesize);

    ImGui::SliderFloat("Tile Size", &m_dungeon.m_tilesize, 5.0f, 20.0f);
 
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

    if (ImGui::Button("Generate Dungeon")) {
        if (generate)
            generate = false;
        else
            generate = true;
    }

    ImGui::InputInt("Dungeon width", &w);
    ImGui::InputInt("Dungeon height", &h);

    if (ImGui::Button("Re-Generate Dungeon")) {
        m_dungeon = Dungeon(w, h);
        setVAO();
    }
    

    //int seed = 0;
    //ImGui::InputInt("Seed", &seed);


    glClear(GL_COLOR_BUFFER_BIT);

    glBindVertexArray(vao);     // bind the vertex array object for rendering

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);


    if(generate) glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, m_tileInstances.size());

    //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

}

void Renderer::setVAO()
{
    m_tileInstances.clear();

    for (int y = 0; y < m_dungeon.getHeight(); y++)
    {
        for (int x = 0; x < m_dungeon.getWidth(); x++)
        {
            m_tileInstances.push_back({ glm::vec2(x, y), int(m_dungeon.get(x,y)) });
        }
    }

    glGenBuffers(1, &instanceVAO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVAO);
    glBufferData(GL_ARRAY_BUFFER, m_tileInstances.size() * sizeof(TileInstance), m_tileInstances.data(), GL_STATIC_DRAW);
    // location 2 = tile position
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(TileInstance), (void*)0);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);

    // location 3 = tile type
    glVertexAttribIPointer(3, 1, GL_INT, sizeof(TileInstance), (void*)offsetof(TileInstance, type));
    glEnableVertexAttribArray(3);
    glVertexAttribDivisor(3, 1);
}

void Renderer::setMat4(const std::string& name, const glm::mat4& value)
{
    m_shader.setUniformMat4(name, value);
}

