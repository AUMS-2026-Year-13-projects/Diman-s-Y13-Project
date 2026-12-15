#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/noise.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include "shaders.hpp"
#include "camera.hpp"
#include "perlin.hpp"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "textures.hpp"
#include "simplex.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
float lastX = SCR_WIDTH/2;
float lastY = SCR_HEIGHT/2;

Camera camera = Camera(90.0f, glm::vec3(0,0,5.0f));

// g++ src/main.cpp src/glad.c src/utils/shaders.cpp src/utils/camera.cpp src/utils/perlin.cpp src/utils/textures.cpp include/imgui/imgui.cpp include/imgui/imgui_draw.cpp include/imgui/imgui_tables.cpp include/imgui/imgui_widgets.cpp include/imgui/backends/imgui_impl_glfw.cpp include/imgui/backends/imgui_impl_opengl3.cpp -Iinclude/ -Iinclude/imgui/ -Iinclude/imgui/backends/ -Llib -lglfw3 -lopengl32 -lgdi32 -o main.exe && main.exe

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.05f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    camera.yaw += xoffset;
    camera.pitch += yoffset;

    if(camera.pitch > 89.0f)
        camera.pitch = 89.0f;
    if(camera.pitch < -89.0f)
        camera.pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
    direction.y = sin(glm::radians(camera.pitch));
    direction.z = sin(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
    camera.direction = glm::normalize(direction);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.WantCaptureMouse = true;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();
    //style.FontSizeBase = 16.0f;
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    const char* glsl_version = nullptr;
    ImGui_ImplOpenGL3_Init(glsl_version);

    Shader testShader = Shader("src/shaders/vertex.glsl","src/shaders/frag.glsl");

    enum TerrainAlgos {
        PERLIN,
        SIMPLEX
    };

    enum TerrainAlgos currentAlgorithm = PERLIN;

    struct TerrainSettings {
        float seed;
        float persistence;
        float octaves;
        float max_height;
        float scale;
    };

    struct TerrainSettings simplexSettings = {0, 1, 0, 0, 1};
    struct TerrainSettings perlinSettings = {0, 1, 0, 0, 1};

    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f
    };

    // float vertices[] = {
    //     -0.5f, 0, -0.5f,
    //      0.5f, 0, -0.5f,
    //      0.5f, 0, 0.5f,
    //      0.5f, 0, 0.5f, 
    //     -0.5f, 0, 0.5f,
    //     -0.5f, 0, -0.5f,
    // };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    // glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(sizeof(float)*3));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0); 

    glBindVertexArray(0);

    glm::mat4 projection = glm::mat4(1.0f);
    projection = glm::perspective(glm::radians(camera.fov), 800.0f/600.0f, 0.1f, 100.0f);
    glm::mat4 view;
    view = glm::lookAt(camera.position,camera.position + camera.direction, glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 model = glm::mat4(1.0f);

    // glfwSetCursorPosCallback(window, mouse_callback);  
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);  

    float angle = 0;
    float lastFrame = 0.0f;
    float deltaTime = 0.0f;
    
    static float cell_size = 1;
    float octaves = 1;
    float seed = 1;

    std::vector<float> saved_world;
    
    // for (int x=camera.position.x-50; x<camera.position.x+50; x+=1) (int){
    //     for (int z=camera.position.z-50; z<camera.position.z+50; z+=1) {
    //         glm::vec2 chunk_coords = glm::vec2((int)x/8,(int)z/8);
    //     }
    // }

    bool toggle_mouse = false;
    float max_height = 1.0f;
    float percistence = 0.1f;

    float render_distance = 50.0f;

    bool face_culling = false;
    bool polygon_mode = false;

    Texture grassTexture = Texture("./src/images.jpg", false);

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame; 
        float speed = 5.5f * deltaTime;

        view = glm::lookAt(camera.position,camera.position + camera.direction, glm::vec3(0.0f, 1.0f, 0.0f));
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            glm::vec3 tempDir = glm::normalize(glm::vec3(camera.direction.x, 0, camera.direction.z));
            camera.position += (tempDir * speed);
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            glm::vec3 tempDir = glm::normalize(glm::vec3(camera.direction.x, 0, camera.direction.z));
            camera.position -= (tempDir * speed);
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            camera.position += (camera.right * speed);
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            camera.position -= (camera.right * speed);
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            camera.position.y += speed;
        }
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
            camera.position.y -= speed;
        }
        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) {
            if (toggle_mouse == true) {
                glfwSetCursorPosCallback(window, mouse_callback);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);  
            } else {
                glfwSetCursorPosCallback(window, nullptr);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            }
            toggle_mouse = !toggle_mouse;
        }

        camera.right = glm::normalize(glm::cross(camera.direction, glm::vec3(0,1,0)));
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        grassTexture.bindTexture(GL_TEXTURE0);
        glBindVertexArray(VAO);
        for (int x=camera.position.x-render_distance; x<camera.position.x+render_distance; x+=1) {
            for (int z=camera.position.z-render_distance; z<camera.position.z+render_distance; z+=1) {
                glm::vec2 chunk_coords = glm::vec2((int)x/8,(int)z/8);
                model = glm::mat4(1);
                if (currentAlgorithm == PERLIN) {
                    // model = glm::translate(model, glm::vec3(x,octavesperlin(x,z,perlinSettings.scale, perlinSettings.octaves, perlinSettings.persistence, perlinSettings.seed)*perlinSettings.max_height,z));
                    model = glm::translate(model, glm::vec3(x,perlina(x,z,perlinSettings.scale, perlinSettings.seed)*perlinSettings.max_height,z));
                } else if (currentAlgorithm == SIMPLEX) {
                    model = glm::translate(model, glm::vec3(x,simplex(x*simplexSettings.scale, z*simplexSettings.scale, simplexSettings.seed)*simplexSettings.max_height,z));
                }
                glUseProgram(testShader.shaderProgram);
                testShader.setUniform("model", model);
                testShader.setUniform("projection",projection);
                testShader.setUniform("view", view);
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Terrain settings");
        ImGui::Text("Perlin noise settings");
        if (ImGui::Button("Enable perlin")) {
            currentAlgorithm = PERLIN;
        };
        ImGui::SliderFloat("Scale", &(perlinSettings.scale), 1.0f, 100.0f);
        ImGui::SliderFloat("Octaves", &(perlinSettings.octaves), 1.0f, 10.0f);
        ImGui::SliderFloat("Max height", &(perlinSettings.max_height), 1.0f, 100.0f);
        ImGui::SliderFloat("Percistence", &(perlinSettings.persistence), 1.0f, 64.0f);
        ImGui::SliderFloat("Seed", &(perlinSettings.seed), 1.0f, 64.0f);

        ImGui::Text("Simplex noise settings");
        if (ImGui::Button("Enable simplex")) {
            currentAlgorithm = SIMPLEX;
        };
        ImGui::SliderFloat("Scale2", &(simplexSettings.scale), 0.0f, 1.0f);
        ImGui::SliderFloat("Octaves2", &(simplexSettings.octaves), 1.0f, 10.0f);
        ImGui::SliderFloat("Max height2", &(simplexSettings.max_height), 1.0f, 100.0f);
        ImGui::SliderFloat("Percistence2", &(simplexSettings.persistence), 1.0f, 64.0f);
        ImGui::SliderFloat("Seed2", &(simplexSettings.seed), 1.0f, 64.0f);
        ImGui::End();

        ImGui::Begin("Graphics Congiuration");
        ImGui::SliderFloat("Render distance", &render_distance, 1.0f, 100.0f);
        ImGui::Text((std::string("Frames per second: ")+ std::to_string(1/deltaTime)).c_str());
        ImGui::Text((std::string("Seconds per frame: ")+ std::to_string(deltaTime)).c_str());
        if (ImGui::Button("Face culling")) {
            if (face_culling) {
                glDisable(GL_CULL_FACE);
                face_culling = false;
            } else {
                glEnable(GL_CULL_FACE);
                face_culling = true;
            }
        }

        if (ImGui::Button("Line mode")) {
            if (polygon_mode) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                face_culling = false;
            } else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                face_culling = true;
            }
        }

        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(testShader.shaderProgram);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}