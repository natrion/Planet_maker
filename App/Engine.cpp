//
// Created by matúš.Ferenci on 12/12/2026.
//
#include "Engine.h"
#include <fstream>
#include <sstream>
#include <string>

void Engine::error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

void Engine::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    std::cout << "input detected " << std::endl;

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void Engine::Init()
{
    //setting up variables from glocal constants
    width = SCREEN_WIDTH;
    height = SCREEN_HEIGHT;

    //Initialization glfw
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        exit(EXIT_FAILURE);
    }
    //setting error callback
    glfwSetErrorCallback(error_callback);

    //creating a window
    if (CreateWindow() == -1)
        exit(EXIT_FAILURE);

    //setting up openGL
    if (SetUpOpenGL()== -1)
        exit(EXIT_FAILURE);

    //setting the place ofkey callbacks
    glfwSetKeyCallback(window, key_callback);

    //making render pipeline and vertex buffers
    if (CreatePlanetRenderPipeline() == -1)
        exit(EXIT_FAILURE);

}

int Engine::CreateWindow()
{
    //setting hints
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //creating window
    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Planet_Maker", NULL, NULL);

    //checking if window exists
    if (!window)
    {
        glfwTerminate();
        std::cerr << "Failed to create a window\n";
        return -1;
    }
    Engine::window = window;
    return 0;

}
int Engine::SetUpOpenGL()
{
    //maiking OPEN GL context curent setting
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }
    //setting frame buffer size
    glfwGetFramebufferSize(window, &width, &height);
    //setting the wiewport where openGL will be rendered
    glViewport(0, 0, width, height);
}
int Engine::CreatePlanetRenderPipeline()
{

    if (MakeFragVertProgram(PLANET_FRAG_SHADER_PATH,PLANET_VERT_SHADER_PATH, Planet::VertFragProgram)== -1)
        return -1;
    if (CreatePlanetVOBandVAB()== -1)
        return -1;
}


int Engine::MakeFragVertProgram(std::string frag_shader_path,std::string vert_shader_path , GLuint& program)
{
    //laoding shader texts
    std::optional<std::string>  vertex_shader_text = GetFile(frag_shader_path);
    if (!vertex_shader_text.has_value())
    {std::cerr << "Failed to find " + frag_shader_path + "\n";return -1;}

    std::optional<std::string>  fragment_shader_text = GetFile(vert_shader_path);
    if (!fragment_shader_text.has_value())
    {std::cerr << "Failed to find " + vert_shader_path + "\n";return -1;}
    //turning them into c texts
    const char* vertex_shader_Gltext = vertex_shader_text.value().c_str();\
    const char* fragment_shader_Gltext = vertex_shader_text.value().c_str();

    //creating vertex shader
    GLint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1,&vertex_shader_Gltext , NULL);
    glCompileShader(vertex_shader);
    if (FindIfShaderCompiled(vertex_shader) == -1)return -1;

    //creating frag shader
    GLint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_Gltext, NULL);
    glCompileShader(fragment_shader);
    if (FindIfShaderCompiled(fragment_shader) == -1)return -1;

    //combining them into a program
    program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);
    if (FindIfProgramCompiled(program) == -1)return -1;

    //deleting shaders
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    return 0;
}
int Engine::FindIfShaderCompiled(GLint shader)
{
    GLint success = 0;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
    if (!success)
    {
        GLint logLength;

        glGetShaderiv(shader,GL_INFO_LOG_LENGTH,&logLength);
        std::string log(logLength, '\0');

        glGetShaderInfoLog(shader,logLength,nullptr,log.data());

        std::cout << "Shader compilation failed:\n" << log << std::endl;
        return -1;
    }
    return 0;
}
int Engine::FindIfProgramCompiled(GLint program)
{
    GLint success = 0;
    glGetProgramiv(program,GL_COMPILE_STATUS,&success);
    if (!success)
    {
        GLint logLength;

        glGetProgramiv(program,GL_INFO_LOG_LENGTH,&logLength);
        std::string log(logLength, '\0');

        glGetProgramInfoLog(program,logLength,nullptr,log.data());

        std::cout << "Shader compilation failed:\n" << log << std::endl;
        return -1;
    }
    return 0;
}
int Engine::CreatePlanetVOBandVAB()
{
    glGenBuffers(1, &Planet::planetVOB);
    glBindBuffer(GL_ARRAY_BUFFER, Planet::planetVOB);
    //glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    const GLint vpos_location = glGetAttribLocation(Planet::VertFragProgram, "height");

    glGenVertexArrays(1, &Planet::planetVAB);
    glBindVertexArray(Planet::planetVAB);
    glEnableVertexAttribArray(vpos_location);
    glVertexAttribPointer(vpos_location, 1, GL_FLOAT, GL_FALSE,0, NULL);
}

std::optional<std::string> Engine::GetFile(std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
        return std::nullopt;
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void Engine::StartGame()
{

}
void Engine::StartLoop()
{
    deltaTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {

    }
}