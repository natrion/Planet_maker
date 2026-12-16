//
// Created by matúš.Ferenci on 11/12/2026.
//

#ifndef PLANET_MAKER_PLANET_H
#define PLANET_MAKER_PLANET_H
#include <list>
#include <map>
#include <vector>

#endif //PLANET_MAKER_PLANET_H

#include <iostream>
#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include <linmath.h>

#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>


//the inicial screen size
constexpr int SCREEN_WIDTH = 1300, SCREEN_HEIGHT =1000;


//the number of chunks a chunks splits to in the side so if this is 3 it means it wil split to 3 by 3 grid so 9 chunks
constexpr int CHUNK_SIDE_SUB_DEVISION = 3;
//the number of side vertex in each chunk
constexpr int CHUNK_SIDE_VERTEXES = 100;
//the smallest possible quad size (determens the smalest possible chunk that can be created)
constexpr float SMALLEST_POSSIBLE_SUBDIVISION = 0.1f;
//how far do you are from chunk * chunk size  if that is smaller then DISTANCE_LOAD_SUB_CHUNKS_MUL the smaller chunks laod
constexpr float DISTANCE_LOAD_SUB_CHUNKS_MUL = 2.0;

//paths to differnet shaders
constexpr std::string PLANET_VERT_SHADER_PATH = "planet.vert";
constexpr std::string PLANET_FRAG_SHADER_PATH = "planet.frag";
constexpr std::string PLANET_TERRAIN_GENERATION_SHADER_PATH = "";

class Planet;
class Camera;

struct perVertexInf
{
    float height;//height from r
    vec2 uv;
};


class Chunk
{
    public:
        //-----chunk incialization-------
        // creates itself runs CalculateChunkVertexesAndIndeces and sets up variables
        void init(int side, float size, vec2 relPos, Planet* planet);


        //-----------runtime-----------
        //draws itself if it is visible and children shoudnt be subdivieded or renderes its children if it visible and should subdivide
        void Render();
        //uploads vertxes and Indeces to GPU
        void SpecifiVertexesAndIndecesToGPU();
        //draws the chunk on the GPU
        void Draw();
        //looks runs CanChunkBeSeen --set the isVisible acordingly
        //if it is not visible then set (isVisible and childrenVisible) to false and run AjustToCameraPos on all children so that they are also not rendered
        //if it is true run ShouldChunkBeSubdivided --
            //if that is true then set childrenVisible to true and run AjustToCameraPos on each child
        void AjustToCameraPos(Camera* camera);
        //calculates from the chunk and planet inf if chunk can be seen also it automaticly return false if parent is false (doesnt do that if doesnt have one)
        bool CanChunkBeSeen(Camera* camera);
        bool ShouldChunkBeSubdivided(Camera* camera); //calculates from DISTANCE_LOAD_SUB_CHUNKS_MUL if chunk should be subdivieded
        //crates all children with init
        void CreateChildren();// creates children runs init on all
        //calculates perVertexInf and indecies
        void CalculateChunkVertexesAndIndeces();
        //-----------deletion----------
        //dealocates itself and all its children
        void Destroy();

    private:
        bool isVisible;
        bool childrenVisible;
        bool wasCalculated;
        std::list<Chunk*> children;
        Chunk* parent;
        int side;
        float size;
        vec2 relPos;
        Planet* planet;
        std::array<perVertexInf,SIDE_VERTEXES*SIDE_VERTEXES> vertexes;
        std::array<int,SIDE_VERTEXES*SIDE_VERTEXES> indeces;

};

class Planet
{
    public:
        //creates planet class sets radius creates 6 sides
        void init(float size);
        //renders all sides
        void Render();
        //
        void AjustToCameraPos(Camera* camera);

        //dealoctaes evrithing removes itself from list with id runs desroy on all sides
        void Destroy();

        static GLuint VertFragProgram;

        static GLuint planetVAB;
        static GLuint planetVOB;

        static GLuint planetTransfromMatrix_uniformLocation;
        static GLuint cameraProjectionMatrix_uniformLocation;
        static GLuint planetRadius_uniformLocation;

        static GLuint chunkPos_uniformLocation;
        static GLuint chunkSize_uniformLocation;
        static GLuint chunkOrientation_uniformLocation;
    private:
        //planet radius
        float radius;
        //1.up 2.down 3.left 4.right 5.forward 6.back
        std::array<Chunk,6> sides;
        //its uniqe id insade map
        int id;

};

class Camera
{
public:

    //-------------------inicializes camera------------
    void init(vec3 pos,vec3 rot,float nearPlane, float farPlane,float fov, float tartingPlaneSize  );

    //-------------------camera change-------------------
    //first cahnges the camera inf and then changes the matrix
    void MoveCameraTo(vec3 pos);
    void RotateCameraTo(vec3 rot);
    void ChangeCameraTo(float nearPlane, float farPlane,float fov, float tartingPlaneSize);

    //--------------get functions------------------
    vec3* GetCameraPos();
    vec3* GetCameraRotation();
    mat4x4* GetCameraProjectionMatrix();
private:
    vec3 pos;
    vec3 rot;
    float nearPlane;
    float farPlane;
    float fov;
    float tartingPlaneSize ;
    mat4x4 projectionMatrix;

};
class Engine
{
public:

    //-----------------on start-----------------
    //calls create window then CreateRenderPipeline and makes camera after that it runs loop
    void Init();
    //creates window inicalizes contex and sets w
    int CreateWindow();
    //incializes contex runs other functionds
    int SetUpOpenGL();
    //comipiles shader creates shader and creates program
    int CreatePlanetRenderPipeline();
    static int MakeFragVertProgram(std::string frag_shader_path,std::string vert_shader_path , GLuint& program);
    int CreatePlanetVOBandVAB();
    //makes planets creates Camera start game logic
    void StartGame();
    //contains game loop
    void StartLoop();

    //-----------------runtime-----------------
    //updates evrithing non render related calles AjustToCameraPos
    void UpdateGame();
    //sets up wiewport, and other
    void PreRender();
    //runs render on all planets
    void Render();
    //does all post-processing on frame buffer
    void DoPostProcessing();

    //handles errors
    static void error_callback(int error, const char* description);
    //runs camera change
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    //-----------------GET functions-----------------
    //gets the camera
    Camera* GetCamera();
    GLFWwindow* GetWindow();
    //gets uniqe id ++ and then retunrs its lenght
    unsigned int GetNewUniqeId();
    //-----------------Game is closed-----------------
    //calles destroy on all planets dealocates evrithing
    void CloseApp();

    //---------helper functions
    static std::optional<std::string> GetFile(std::string& path);
    static int FindIfShaderCompiled(GLint shader);
    static int FindIfProgramCompiled(GLint program);

private:
    unsigned int uniqeIDCoiunter;
    std::map<uint,Planet> planets;

    Camera camera;
    int width = 1300, height =1000;
    int deltaTime = 0;
    GLFWwindow* window;
};
Engine gEngine;
