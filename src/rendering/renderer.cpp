#include "renderer.h"

#include "core/Tile.h"

int w = 100, h = 100; // dungeon width and height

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
    m_shader.Unbind();
}

float getDeltaTime()
{
    static float lastTime = 0.0f;

    float currentTime = glfwGetTime();
    float deltaTime = currentTime - lastTime;
    lastTime = currentTime;

    return deltaTime;
}

// render function iterates through the dungeon tiles and renders them based on their type (wall or floor).
void Renderer::render(Dungeon& dungeon)
{
    float gridWidth = dungeon.m_map.m_width * dungeon.m_tilesize;
    float gridHeight = dungeon.m_map.m_height * dungeon.m_tilesize;

    offsetX = (m_width - gridWidth) * 0.5f;
    offsetY = (m_height - gridHeight) * 0.5f;

    m_shader.setFloat("u_TileSize", dungeon.m_tilesize);
    //shader.setVec2("u_Offset", glm::vec2(offsetX, offsetY));
    m_shader.setVec2("u_Offset", glm::vec2(0, 0));

	draw(dungeon);
}

void Renderer::draw(Dungeon& dungeon)
{
    ImGui::SliderFloat("Tile Size", &dungeon.m_tilesize, 5.0f, 20.0f);    
 
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

    if (ImGui::Button("Generate Dungeon")) {
        if (generate)
            generate = false;
        else
            generate = true;
    }

    ImGui::InputInt("Dungeon width", &w);
    ImGui::InputInt("Dungeon height", &h);

    if (ImGui::Button("Re-Generate Dungeon") && (w <= 400 && h <= 300)) {
        dungeon = Dungeon(w, h);
    }
    

    //int seed = 0;
    //ImGui::InputInt("Seed", &seed);


    glClear(GL_COLOR_BUFFER_BIT);

    glBindVertexArray(vao);     // bind the vertex array object for rendering


    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    for (int y = 0; y < dungeon.m_map.m_height && generate; y++)
    {
        for (int x = 0; x < dungeon.m_map.m_width; x++)
        {
            Tile tile = dungeon.get(x, y);

            //std::cout << "Tile at (" << x << ", " << y << "): " << int(tile) << std::endl;

            m_shader.setTileColor("u_TileCode", int(tile)); // set the tile color based on the tile type

            m_shader.setVec2("u_TilePos", glm::vec2(x, y));

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);    // draw the tile using the index buffer
        }
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

}

void Renderer::setMat4(const std::string& name, const glm::mat4& value)
{
    m_shader.setUniformMat4(name, value);
}

