#ifndef PLANET_MAKER_PLANET_H
#define PLANET_MAKER_PLANET_H
#include <list>
#include <map>
#include <vector>


#include <iostream>
#define GLFW_INCLUDE_NONE

#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include <linmath.h>

#include <array>
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <string_view>
#include <optional>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#endif //PLANET_MAKER_PLANET_H
#include <deque>
//the inicial screen size
constexpr int SCREEN_WIDTH = 1300, SCREEN_HEIGHT =1000;

constexpr unsigned int MAX_CHUNK_NUMBER_IN_CPU = 1000;
//size of a dispatch
constexpr _unaligned int DISPATCH_GROUP_SIZE = 64;
//the number of chunks a chunks splits to in the side so if this is 3 it means it wil split to 3 by 3 grid so 9 chunks
constexpr int CHUNK_SIDE_SUB_DEVISION = 3;
//the number of side vertex in each chunk
constexpr int CHUNK_SIDE_VERTEXES = 100;
//the smallest possible vjunk size (determens the smalest possible chunk that can be created)
constexpr float SMALLEST_POSSIBLE_CHUNK_SIZE = 10.0f;
// chunk subdivides into smalled chunks when player is closer then chunk size * DISTANCE_LOAD_SUB_CHUNKS_MUL
constexpr float DISTANCE_LOAD_SUB_CHUNKS_MUL = 2.0;

//paths to differnet shaders
constexpr std::string_view  PLANET_VERT_SHADER_PATH = "planetTerrain.vert";
constexpr std::string_view  PLANET_FRAG_SHADER_PATH = "planetTerrain.frag";
constexpr std::string_view  PLANET_TERRAIN_GENERATION_SHADER_PATH = "planetTerrain.comp";
constexpr std::string_view  PLANET_NORMAL_TERRAIN_GENERATION_SHADER_PATH = "planetTerrainNormal.comp";

class Planet;
class Camera;


struct perVertexInf
{
    float height;//height from r

    //when tangent plane is create on point on the swere of that vertex the x and y
    //differnce on that tangent plane is mapped here
    //(the direction of the x and y on the plane is given by the chunk cube side, each has own arbatrari directions for x, y)
    glm::vec3 normalDiff;
};
class Transform {
    public:
        class TransfromVector {
        public:
            TransfromVector(Transform* transform,glm::vec3 vector );
            Transform* transform;
            glm::vec3 vector;
            TransfromVector& operator=(glm::vec3 vector);
            operator glm::vec3();
        };
    TransfromVector pos;
    TransfromVector rot;//(is in eurel angles and degrees)
    TransfromVector scale;
    glm::mat4 GetMatrix();
    void CreateMatrix();
    glm::mat4 matrix;
    Transform(glm::vec3 new_pos,glm::vec3 new_rot,glm::vec3 new_scale);
};

class Chunk
{
    public:
        //-----chunk incialization-------
        // creates itself runs CalculateChunkVertexesAndIndeces and sets up variables
        Chunk(int side, float size, glm::vec2 relPos, Planet* planet);


        //-----------runtime-----------
        //draws itself if it is visible and children shoudnt be subdivieded or renderes its children if it visible and should subdivide
        void Render();
        //draws the chunk on the GPU
        void Draw();
        //looks runs CanChunkBeSeen --set the isVisible acordingly
        //if it is not visible then set (isVisible and childrenVisible) to false
        //if it is true ste viseble to true and  run ShouldChunkBeSubdivided --
            //if that is true then set childrenVisible to true and run AjustToCameraPos on each child
        void AjustToCameraPos(Camera* camera);
        //calculates from the chunk and planet inf if chunk can be seen also it automaticly return false if parent is false (doesnt do that if doesnt have one)
        bool CanChunkBeSeen(Camera* camera);
        bool ShouldChunkBeSubdivided(Camera* camera); //calculates from DISTANCE_LOAD_SUB_CHUNKS_MUL if chunk should be subdivieded
        //crates all children with init
        void CreateChildren();// creates children runs init on all
        //calculates perVertexInf and indecies
        void CalculateChunkVertexes();
        void FindBoundingSphere();
        glm::vec3 GetRealPos(glm::vec2);
        //-----------deletion----------
        //dealocates itself and all its children
        void Destroy();

    private:
        bool isVisible;
        bool childrenVisible;
        bool hasCalculatedVertexes;
        std::vector<Chunk*> children;
        Chunk* parent;
        // 0 right(1,0,0); 1 left(-1,0,0);2 up (0,1,0); 3 down (0,-1,0); 4 front(0,0,1); 5 back (0,0,-1)
        int side;
        float size;
        glm::vec2 relPos;//rel to cube side
        Planet* planet;

        float boundingSphereR;
        glm::vec3 boundingSphereRelPos;//rel to planet

        std::vector<perVertexInf> vertexes;
};

class Planet
{
    public:
        float radius;
        //creates planet class sets radius creates 6 sides
        Planet(float radius,float MaxHeight);
        //renders all sides
        void Render();
        //
        void AjustToCameraPos(Camera* camera);

        //dealoctaes evrithing removes itself from list with id runs desroy on all sides
        void Destroy();

        //comipiles shader creates shader and creates programs and finds unifrom locations
        static int  CreatePlanetRenderPipeline();
        static std::vector<unsigned int> CreatePlanetChunkIndices(unsigned int chunkSideVertexes);
        inline static int IndicesNumber;

        static int CreatePlanetVOB_VAB_EBO();
        static int FindPlanetUnifromLocationsAndBuffers();
        static int FindProgramsUniversalUniforms(GLuint program, int uniUniformProgId);
        //chnages side of cube id to its normal vector
        glm::vec3 ToPlanetRelPos(glm::vec3 RealPos);

        inline static GLuint VertFragProgram;
        inline static GLuint TerrainCompProgram;
        inline static GLuint TerrainNormalCompProgram;

        inline static GLuint planetVAO;
        inline static GLuint planetVBO;
        inline static GLuint planetEBO;
        inline static GLuint planetTerrainCompBuffer;

        //--------------------------uniform locations of vertex and fragment program--------
        inline static GLuint FV_cameraViewMatrix_uniformLocation;
        inline static GLuint FV_cameraProjectionMatrix_uniformLocation;
        inline static GLuint FV_planetTransformMatrix_uniformLocation;

        //---------------uniform locations of compute programs and vert frag program--------
        //0 is Vert/frag program 1 is comp terrain height program 3 is comp terrain normal program
        inline static std::array<GLint,3>  chunkSideVertex_uniformLocation{};
        inline static std::array<GLint,3> planetRadius_uniformLocation{};

        inline static std::array<GLint,3>  chunkPos_uniformLocation{};
        inline static std::array<GLint,3>  chunkSize_uniformLocation{};
        inline static std::array<GLint,3>  chunkOrientation_uniformLocation{};

        //planets transform
        Transform transform;
        //1.up 2.down 3.left 4.right 5.forward 6.back
        std::array<Chunk,6> sides;

        float maxHeight;
        //-----Get functions------
        float GetRadius();
        int GetId();
    private:
        //its uniqe id insade map
        int id;

};
class Camera
{
public:

    //-------------------inicializes camera------------
    Camera(glm::vec3 pos,glm::vec3 rot,float nearPlane, float farPlane,float fov,float orthographicSize,bool isOrthographic);

    //-------------------camera change-------------------
    //first cahnges the camera inf and then changes the matrix
    void MoveTo(glm::vec3 pos);
    void RotateTo(glm::vec3 rot);
    void ChangeToPerspective(float nearPlane, float farPlane,float fov);
    void ChangeToorthOgraphic(float orthographicSize,float nearPlane, float farPlane);
    void UpdateCamera();
    //all of mthese also changes wiew matrix and projection matrix

    //--------------get functions------------------
    glm::vec3* GetPos();
    glm::vec3* GetRot();

    glm::mat4& GetProjectionMatrix(bool isForGPUDrawing);
    glm::mat4& GetViewMatrix(bool isForGPUDrawing);

    //testing camera is for looking at culling and other calciulations Drawing is done with it
    //but CPU culling logic and other logic is done with the original camera
    bool HasTestingCamera;
    Camera* testingCamera;
    bool IsBoundingSphereVisible(glm::vec3 pos,float radius);
private:
    glm::vec3 pos;
    glm::vec3 rot; // eurel angles in degrees

    float nearPlane;
    float farPlane;
    float fov;// in degrees
    float orthographicSize;//the area of the ortho screen
    bool isOrthographic;

    glm::mat4 projectionMatrix;
    glm::mat4 viewMatrix;

    void CreateProjectionMatrix();
    void CreateViewMatrix();

    //std vector is normal.x normal.y normal.z distance= of the frustom plane---it is left right bottom top nera far frustum plane
    std::array<glm::vec4,6> frustum;
    void CreateFrustum();
};
class Engine
{
public:

    //-----------------on start-----------------
    //calls create window then CreateRenderPipeline and makes camera after that it runs loop
    Engine();
    //creates window inicalizes contex and sets w
    int CreateWindow();
    //incializes contex runs other functionds
    int SetUpOpenGL();

    static int MakeFragVertProgram(std::string frag_shader_path,std::string vert_shader_path , GLuint& program);
    static int MakeCompProgram(std::string comp_shader_path, GLuint& program);

    //makes planets creates Camera start game logic
    void StartGame();
    //contains game loop
    void StartLoop();

    //-----------------runtime-----------------
    //updates evrithing non render related calles AjustToCameraPos
    void UpdateGame();
    //runs render on all planets
    void Render();
    //does all post-processing on frame buffer
    void DoPostProcessing();

    //handles errors
    static void error_callback(int error, const char* description);
    //runs camera change
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    //mouse callback
    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
    //widow resize callback
    static void Frame_buffer_Resize_Callback(GLFWwindow* window, int width, int height);
    //mouse scrolling callback
    static void Scroll_Callback(GLFWwindow* window, double xOffset, double yOffset);

    //-----------------GET and ADD functions-----------------
    //gets the camera
    Camera* GetCamera();
    GLFWwindow* GetWindow();
    float GetDeltaTime();
    glm::ivec2* GetWiewportSize();
    void AddPlanet(Planet* planet);
    //gets uniqe id ++ and then retunrs its lenght
    unsigned int GetNewUniqeId();
    //-----------------Game is closed-----------------
    //calles destroy on all planets dealocates evrithing
    void CloseApp();

    //---------helper functions
    static std::optional<std::string> GetFile(std::string& path);
    static int FindIfShaderCompiled(GLint shader, std::string shaderNameOrPath);
    static int FindIfProgramCompiled(GLint program,std::string shadersNamesOrPaths);
    static void ClearAllErrors(int line ,const char* function);


    int width = 1300, height =1000;
    double mouseX = 0; double mouseY= 0;

    //for testing
    float speed = 1 ;
    bool isCameraRotating = true;
    bool magicTestingCameraOn = false;

    //chunk size observing
    int totalStoredChunks = 0;
    std::deque<Chunk*> storedChunks = std::deque<Chunk*>();
private:

    unsigned int uniqeIDCoiunter;
    std::map<unsigned int,Planet*> planets;

    Camera* camera;

    int deltaTime = 0;

    GLFWwindow* window;
};
extern Engine* gEngine;

#define CLEAR_ERRORS() Engine::ClearAllErrors(__LINE__,__func__);
#define CLE Engine::ClearAllErrors(__LINE__,__func__);