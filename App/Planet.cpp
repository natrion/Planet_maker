
#include "Engine.h"
std::vector<int> Planet::CreatePlanetChunkIndices(unsigned int chunkSideVertexes) {
    int planetChunkIndicesLenght = pow(chunkSideVertexes-1,2)*6;

    std::vector<int> planetChunkIndices = std::vector<int>(planetChunkIndicesLenght);
    for (unsigned int x = 0; x < chunkSideVertexes-1; x++) {
        for (unsigned int y = 0; y < chunkSideVertexes-1; y++) {
            int QuadIndex = x*chunkSideVertexes + y;
            planetChunkIndices[QuadIndex*6+0] = x*chunkSideVertexes + y;
            planetChunkIndices[QuadIndex*6+1] = (x+1)*chunkSideVertexes + y;
            planetChunkIndices[QuadIndex*6+2] = x*chunkSideVertexes + (y+1);
            planetChunkIndices[QuadIndex*6+3] = (x+1)*chunkSideVertexes + y;
            planetChunkIndices[QuadIndex*6+4] = (x+1)*chunkSideVertexes + (y+1);
            planetChunkIndices[QuadIndex*6+5] = x*chunkSideVertexes + (y+1);
        }
    }
}


int Planet::CreatePlanetVOB_VAB_EBO()
{
    glGenBuffers(1, &Planet::planetVBO);
    glBindBuffer(GL_ARRAY_BUFFER, Planet::planetVBO);
    //glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    const GLint vpos_location = glGetAttribLocation(Planet::VertFragProgram, "height");

    glGenVertexArrays(1, &Planet::planetVAO);
    glBindVertexArray(Planet::planetVAO);
    glEnableVertexAttribArray(vpos_location);
    glVertexAttribPointer(vpos_location, 1, GL_FLOAT, GL_FALSE,0, NULL);

    glGenBuffers(1, &Planet::planetEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Planet::planetEBO);
    std::vector<int> planetChunkIndices = Planet::CreatePlanetChunkIndices(CHUNK_SIDE_VERTEXES);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(float)*planetChunkIndices.size(), planetChunkIndices.data(),GL_STATIC_DRAW);
}
int Planet::CreatePlanetRenderPipeline()
{
    if (Engine::MakeFragVertProgram(std::string(PLANET_FRAG_SHADER_PATH),std::string(PLANET_VERT_SHADER_PATH), Planet::VertFragProgram)== -1)
        return -1;
    if (Engine::MakeCompProgram(std::string(PLANET_TERRAIN_GENERATION_SHADER_PATH),Planet::TerrainCompProgram) == -1)
        return -1;
    if (CreatePlanetVOB_VAB_EBO()== -1)
        return -1;
    if (FindPlanetUnifromLocationsAndBuffers() == -1)
        return -1;
}
int Planet::FindPlanetUnifromLocationsAndBuffers() {

    //vert frag uniforms

    //--------------------------uniform locations of vertex and fragment program--------
    FV_cameraProjectionMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"cameraProjectionMatrix");
    FV_cameraViewMatrix_uniformLocation = glGetUniformLocation(VertFragProgram,"cameraViewMatrix");
    FV_planetTransformMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"planetTransformMatrix");

    FV_chunkSideVertex_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkSideVertex");
    FV_planetRadius_uniformLocation= glGetUniformLocation(VertFragProgram,"planetRadius");
    FV_chunkPos_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkPos");
    FV_chunkSize_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkSize");
    FV_chunkOrientation_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkOrientation");
    //--------------------------uniform locations of compute program--------

    C_planetRadius_uniformLocation= glGetUniformLocation(TerrainCompProgram,"planetRadius");
    C_chunkSideVertex_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkSideVertex");

    C_chunkPos_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkPos");
    C_chunkSize_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkSize");
    C_chunkOrientation_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkOrientation");

    //---------there are some uniforms that will probly not change they are set here------
    glUniform1ui(FV_chunkSideVertex_uniformLocation, CHUNK_SIDE_VERTEXES);
    glUniform1ui(C_chunkSideVertex_uniformLocation, CHUNK_SIDE_VERTEXES);

    return 0;
}