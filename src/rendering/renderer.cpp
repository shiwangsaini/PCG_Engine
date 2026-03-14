#include "renderer.h"

#include "core/Tile.h"

/*
* Renderer class handles rendering of the dungeon. It sets up the shader, projection matrix, and vertex data for rendering tiles.
*/
Renderer::Renderer(GLFWwindow* window,int width, int height) : m_width(width), m_height(height)
{
    m_projection = glm::ortho(0.0f, (float)m_width, 0.0f, (float)m_height);

    std::string vertex = "src/rendering/shaderFiles/vertex.shader";
    std::string fragment = "src/rendering/shaderFiles/fragment.shader";

	shader.init(vertex, fragment);

	shader.Bind();
    shader.setUniformMat4("u_Projection", m_projection);

    ////buffer data
    float vertices[] = {
        1.0f, 1.0f,
        0.0f, 1.0f,
        0.0f, 0.0f,
        1.0f, 0.0f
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
    glBufferData(GL_ARRAY_BUFFER, 8 * sizeof(float), vertices, GL_STATIC_DRAW);

    unsigned int index_buffer;
    glGenBuffers(1, &index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    ////verex attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

}

// unbind shader on destruction
Renderer::~Renderer()
{
    shader.Unbind();
}

// render function iterates through the dungeon tiles and renders them based on their type (wall or floor).
void Renderer::render(Dungeon& dungeon)
{
    float gridWidth = dungeon.m_map.m_width * dungeon.m_tilesize;
    float gridHeight = dungeon.m_map.m_height * dungeon.m_tilesize;

    offsetX = (m_width - gridWidth) * 0.5f;
    offsetY = (m_height - gridHeight) * 0.5f;

	shader.setFloat("u_TileSize", dungeon.m_tilesize);
    shader.setVec2("u_Offset", glm::vec2(offsetX, offsetY));

	draw(dungeon);

}

void Renderer::draw(Dungeon& dungeon)
{
    ImGui::SliderFloat("Tile Size", &dungeon.m_tilesize, 0.0f, 8.0f);
    ImGui::SliderInt("Width", &dungeon.m_width, 10, 200);
    ImGui::SliderInt("Height", &dungeon.m_height, 10, 200);

    int seed = 0;
    ImGui::InputInt("Seed", &seed);

    glClear(GL_COLOR_BUFFER_BIT);

    shader.Bind();
    glBindVertexArray(vao);     // bind the vertex array object for rendering

    if (ImGui::Button("Generate Dungeon")) {
        if (generate)
            generate = false;
        else
            generate = true;
    }

    for (int y = 0; y < dungeon.m_map.m_height && generate; y++)
    {
        for (int x = 0; x < dungeon.m_map.m_width; x++)
        {
            Tile tile = dungeon.get(x, y);

            //std::cout << "Tile at (" << x << ", " << y << "): " << int(tile) << std::endl;

            if (tile == Tile::Wall)
                shader.setVec3("u_Color", glm::vec3(0.3f));
            else  if (tile == Tile::Empty)
                shader.setVec3("u_Color", glm::vec3(0.8f, 0.5f, 0.3f));
            else if (tile == Tile::Floor)
                shader.setVec3("u_Color", glm::vec3(0.8f, 0.8f, 0.8f));
            else if (tile == Tile::Hall)
                shader.setVec3("u_Color", glm::vec3(0.5f, 0.5f, 0.5f));

			shader.setVec2("u_TilePos", glm::vec2(x, y));

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);    // draw the tile using the index buffer
        }
    }
}
