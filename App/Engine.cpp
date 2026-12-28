//
// Created by matúš.Ferenci on 12/12/2026.
//
#include "Engine.h"
#include <fstream>
#include <sstream>
#include <string>
#include <glm/gtx/string_cast.hpp>

void Engine::error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

void Engine::mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    // xpos and ypos are the current cursor position

    if ((xpos!=gEngine->mouseX || gEngine->mouseY !=ypos) && gEngine->isCameraRotating ) {
        glm::vec2 mausChange = glm::vec2(xpos - gEngine->mouseX, ypos - gEngine->mouseY) ;

        Camera* camera = nullptr;
        if (gEngine->magicTestingCameraOn)
            camera = gEngine->GetCamera()->testingCamera;
        else
            camera = gEngine->GetCamera();

        glm::vec3* cameraRot = camera->GetRot();

        camera->RotateTo(*cameraRot  + glm::vec3(-mausChange.y,-mausChange.x,0) );
        gEngine->mouseX = xpos; gEngine->mouseY = ypos;

    }
}
void Engine::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    //closing app
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    ///turning magic testing camera on and off
    if (action == GLFW_PRESS && key ==GLFW_KEY_M)
    {
        gEngine->magicTestingCameraOn = !gEngine->magicTestingCameraOn;

        if (gEngine->magicTestingCameraOn ) {
            Camera* camera = gEngine->GetCamera();

            if (camera->testingCamera == nullptr) {
                camera->testingCamera = new Camera(*camera->GetPos(),*camera->GetRot(),0.1, 10000,90,0,false);
            }else {
                camera->testingCamera->MoveTo(*camera->GetPos());
                camera->testingCamera->RotateTo(*camera->GetRot());
            }

            camera->HasTestingCamera = true;
        }else {
            Camera* camera = gEngine->GetCamera();
            camera->HasTestingCamera = false;
        }

    }


    //----getting camera
    Camera* camera = nullptr;

    if (gEngine->magicTestingCameraOn)
        camera = gEngine->GetCamera()->testingCamera;
    else
        camera = gEngine->GetCamera();

    //moving the camera-------
    glm::quat Rotation = glm::quat(glm::radians(*camera->GetRot()));
    glm::vec3 Forward = Rotation * glm::vec3(0, 0, -1);
    glm::vec3 Up      = Rotation * glm::vec3(0, 1, 0);
    glm::vec3 Right = glm::cross(Forward, Up);

    float speed = gEngine->speed;

    if (key ==GLFW_KEY_W)
        camera->MoveTo(*camera->GetPos() + Forward* speed);
    if (key ==GLFW_KEY_S)
        camera->MoveTo(*camera->GetPos() -Forward* speed);

    if (key ==GLFW_KEY_D)
        camera->MoveTo(*camera->GetPos() + Right* speed);
    if (key ==GLFW_KEY_A)
        camera->MoveTo(*camera->GetPos() -Right* speed);

    if (key ==GLFW_KEY_SPACE)
        camera->MoveTo(*camera->GetPos() + Up* speed);
    if (key ==GLFW_KEY_LEFT_SHIFT )
        camera->MoveTo(*camera->GetPos() -Up* speed);

    if (action == GLFW_PRESS && key == GLFW_KEY_L )
        gEngine-> isCameraRotating = !gEngine-> isCameraRotating;

}
void Engine::Frame_buffer_Resize_Callback(GLFWwindow* window, int width, int height) {
    gEngine->width = width;
    gEngine->height = height;
    //setting wiewport and clearing the frame buffer
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0,0,width,height);

    gEngine->camera->UpdateCamera();
}
void Engine::Scroll_Callback (GLFWwindow* window, double xOffset, double yOffset)
{
    gEngine->speed += yOffset;
}
Engine::Engine()
{
    gEngine = this;

    //setting F variables from glocal constants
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

    //setting the place of callbacks
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window,mouse_callback);
    glfwSetFramebufferSizeCallback(window,Frame_buffer_Resize_Callback);
    glfwSetScrollCallback(window,Scroll_Callback);

    //making render pipeline and vertex buffers
    if (Planet::CreatePlanetRenderPipeline() == -1)
        exit(EXIT_FAILURE);


    //starts game logic
    StartGame();

    //starting the game loop
    StartLoop();
}

int Engine::CreateWindow()
{
    //setting hints
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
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
    //debuging
    glEnable(GL_DEBUG_OUTPUT);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    return 0;
}


int Engine::MakeFragVertProgram(std::string frag_shader_path,std::string vert_shader_path , GLuint& program)
{
    //laoding shader texts
    std::optional<std::string>  vertex_shader_text = GetFile(vert_shader_path);
    if (!vertex_shader_text.has_value())
    {std::cerr << "Failed to find " + vert_shader_path + "\n";return -1;}

    std::optional<std::string>  fragment_shader_text = GetFile(frag_shader_path);
    if (!fragment_shader_text.has_value())
    {std::cerr << "Failed to find " + frag_shader_path + "\n";return -1;}
    //turning them into c texts
    const char* vertex_shader_Gltext = vertex_shader_text.value().c_str();\
    const char* fragment_shader_Gltext = fragment_shader_text.value().c_str();

    //creating vertex shader
    GLint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1,&vertex_shader_Gltext , NULL);
    glCompileShader(vertex_shader);
    if (FindIfShaderCompiled(vertex_shader, vert_shader_path) == -1)return -1;

    //creating frag shader
    GLint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_Gltext, NULL);
    glCompileShader(fragment_shader);
    if (FindIfShaderCompiled(fragment_shader,frag_shader_path) == -1)return -1;

    //combining them into a program
    program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);
    if (FindIfProgramCompiled(program,vert_shader_path+ " and" + frag_shader_path) == -1)return -1;

    //deleting shaders
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    return 0;
}

int Engine::MakeCompProgram(std::string comp_shader_path, GLuint& program)
{
    //laoding shader texts
    std::optional<std::string>  comp_shader_text = Engine::GetFile(comp_shader_path);
    if (!comp_shader_text.has_value())
    {std::cerr << "Failed to find " + comp_shader_path + "\n";return -1;}

    //turning them into c texts
    const char* comp_shader_Gltext = comp_shader_text.value().c_str();

    //creating comp shader
    GLint comp_shader = glCreateShader(GL_COMPUTE_SHADER);
    glShaderSource(comp_shader, 1,&comp_shader_Gltext , NULL);
    glCompileShader(comp_shader);
    if (FindIfShaderCompiled(comp_shader,comp_shader_path) == -1)return -1;

    //combining them into a program
    program = glCreateProgram();
    glAttachShader(program, comp_shader);
    glLinkProgram(program);
    if (FindIfProgramCompiled(program,comp_shader_path) == -1)return -1;

    //deleting shaders
    glDeleteShader(comp_shader);

    return 0;
}
int Engine::FindIfShaderCompiled(GLint shader,std::string shaderNameOrPath)
{
    GLint success = 0;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
    if (!success)
    {
        GLint logLength;

        glGetShaderiv(shader,GL_INFO_LOG_LENGTH,&logLength);
        std::string log(logLength, '\0');

        glGetShaderInfoLog(shader,logLength,nullptr,log.data());

        std::cout << "Shader compilation failed:\n" << log <<"compiling failed on: " + shaderNameOrPath+"\n"<<" good luck with bug fixing, I believe in you \n" << std::endl;
        return -1;
    }
    return 0;
}
int Engine::FindIfProgramCompiled(GLint program,std::string shadersNamesOrPaths)
{
    GLint success = 0;
    glGetProgramiv(program,GL_LINK_STATUS,&success);
    if (!success)
    {
        GLint logLength;

        glGetProgramiv(program,GL_INFO_LOG_LENGTH,&logLength);
        std::string log(logLength, '\0');

        glGetProgramInfoLog(program,logLength,nullptr,log.data());

        std::cout << "Shader compilation failed:\n" << log << "linking failed on: "+shadersNamesOrPaths+"\n"<<"good luck with bug fixing, I believe in you. \n"<<std::endl;
        return -1;
    }
    return 0;
}

std::optional<std::string> Engine::GetFile(std::string& path)
{
    std::ifstream file("App/"+path);

    if (!file.is_open())
        return std::nullopt;
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void Engine::StartGame()
{

    camera = new Camera(
        glm::vec3(0,1400,0),glm::vec3(0,0,0),
        0.01,10000,
        90,0,false );
    /*
    camera = new Camera(
        glm::vec3(0,1400,0),glm::vec3(0,0,0),
        0.01,10000,
        0,10000,true );*/

    Planet* planet = new Planet(1000,40);
}
void Engine::StartLoop()
{

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //geting varibales
        deltaTime = glfwGetTime();

        //updating game logic
        UpdateGame();
        //rendering game
        Render();
        //doing post processing
        DoPostProcessing();
        //swaping finshed textre with what is on screen
        glfwSwapBuffers(window);
        //polling events like mouse clicks window resize
        glfwPollEvents();
    }
}

Camera* Engine::GetCamera() {
    return camera;
}
float Engine::GetDeltaTime() {
    return deltaTime;
}
glm::ivec2* Engine::GetWiewportSize() {
    return new glm::ivec2( width,height );
}
void Engine::AddPlanet(Planet* planet) {
    planets.emplace(planet->GetId(),planet);
}
void Engine::UpdateGame() {
    //Ajusting planets To new CameraPos
    auto it = planets.begin();
    for (int i=0;i<planets.size();i++) {
        Planet* planet = it->second;
        planet->AjustToCameraPos(camera);
        ++it;
    }
    //debuging
    it = planets.begin();
    Planet* planet = it->second;
    /*
    std::cout<<"planet transform Pos: "<<glm::to_string(planet->transform.pos.vector)<<"\n"<<
               "planet transform Rot: "<<glm::to_string(planet->transform.rot.vector) <<"\n"<<
               "planet transform Scale: "<<glm::to_string(planet->transform.scale.vector)<<"\n"<<
               "planet transform matrix: "<< glm::to_string(planet->transform.matrix)<<"\n"
    <<std::endl;*/
    /*    std::cout<<"camera Pos: "<<glm::to_string(*camera->GetPos())<<"\n"<<
               "camera Rot: "<<glm::to_string(*camera->GetRot()) <<"\n"<<
               "camera projection matrix: "<<glm::to_string(camera->GetProjectionMatrix(true))<<"\n"<<
               "camera wiew matrix: "<< glm::to_string(camera->GetViewMatrix(true))<<"\n"
    <<std::endl;*/
}
void Engine::Render() {

    //rendering all planets
    auto it = planets.begin();
    for (int i=0;i<planets.size();i++) {
        Planet* planet = it->second;
        planet->Render();
        ++it;
    }
}

void Engine::DoPostProcessing() {
    //nothing here yet
}
unsigned int Engine::GetNewUniqeId() {
    uniqeIDCoiunter++;
    return uniqeIDCoiunter;
}
void Engine::ClearAllErrors(int line ,const char* function) {

    std::string fun(function);

    while (true)
    {
        int error = glGetError();
        if ( error !=GL_NO_ERROR) {
            std::cout << "gl error in "+fun+ " at line "<<line<< ": " << error<<std::endl ;
        }
        else
            return;
    }
}

