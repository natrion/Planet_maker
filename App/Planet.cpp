
#include "Engine.h"


//-------------------------------------------drawing  creting vertex data, and setting up shaders------------------------
std::vector<unsigned int> Planet::CreatePlanetChunkIndices(unsigned int chunkSideVertexes) {
    int planetChunkIndicesLenght = (chunkSideVertexes-1)*(chunkSideVertexes-1)*6;
    Planet::IndicesNumber = planetChunkIndicesLenght;

    std::vector<unsigned int> planetChunkIndices = std::vector<unsigned int>(planetChunkIndicesLenght);
    int i = 0;
    for (unsigned int x = 0; x < chunkSideVertexes-1; x++) {
        for (unsigned int y = 0; y < chunkSideVertexes-1; y++) {
            planetChunkIndices[i+0] = y*chunkSideVertexes + x;
            planetChunkIndices[i+1] = (y+1)*chunkSideVertexes + x;
            planetChunkIndices[i+2] = y*chunkSideVertexes + (x+1);
            planetChunkIndices[i+3] = (y+1)*chunkSideVertexes + x;
            planetChunkIndices[i+4] = (y+1)*chunkSideVertexes + (x+1);
            planetChunkIndices[i+5] = y*chunkSideVertexes + (x+1);
            i+=6;
        }
    }
    return planetChunkIndices;
}


int Planet::CreatePlanetVOB_VAB_EBO()
{
    glUseProgram(Planet::VertFragProgram);

    glGenBuffers(1, &Planet::planetVBO);
    glBindBuffer(GL_ARRAY_BUFFER, Planet::planetVBO);

    const GLint vpos_location = glGetAttribLocation(Planet::VertFragProgram, "height");

    glGenVertexArrays(1, &Planet::planetVAO);
    glBindVertexArray(Planet::planetVAO);
    glEnableVertexAttribArray(vpos_location);
    glVertexAttribPointer(vpos_location, 1, GL_FLOAT, GL_FALSE,0, NULL);

    glGenBuffers(1, &Planet::planetEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Planet::planetEBO);
    std::vector<unsigned int> planetChunkIndices = Planet::CreatePlanetChunkIndices(CHUNK_SIDE_VERTEXES);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(unsigned int)*planetChunkIndices.size(), planetChunkIndices.data(),GL_STATIC_DRAW);
    return 1;
}
int Planet::CreatePlanetRenderPipeline()
{
    if (Engine::MakeFragVertProgram(std::string(PLANET_FRAG_SHADER_PATH),std::string(PLANET_VERT_SHADER_PATH), Planet::VertFragProgram)== -1)
        return -1;
    CLEAR_ERRORS();
    if (Engine::MakeCompProgram(std::string(PLANET_TERRAIN_GENERATION_SHADER_PATH),Planet::TerrainCompProgram) == -1)
        return -1;
    CLEAR_ERRORS();
    if (CreatePlanetVOB_VAB_EBO()== -1)
        return -1;
    CLEAR_ERRORS();
    if (FindPlanetUnifromLocationsAndBuffers() == -1)
        return -1;

}
int Planet::FindPlanetUnifromLocationsAndBuffers() {

    //vert frag uniforms
    glUseProgram(Planet::VertFragProgram);
    //--------------------------uniform locations of vertex and fragment program--------
    FV_cameraProjectionMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"cameraProjectionMatrix");
    FV_cameraViewMatrix_uniformLocation = glGetUniformLocation(VertFragProgram,"cameraViewMatrix");
    FV_planetTransformMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"planetTransformMatrix");

    FV_chunkSideVertex_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkSideVertex");
    FV_planetRadius_uniformLocation= glGetUniformLocation(VertFragProgram,"planetRadius");
    FV_chunkPos_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkPos");
    FV_chunkSize_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkSize");
    FV_chunkOrientation_uniformLocation= glGetUniformLocation(VertFragProgram,"chunkOrientation");
    //there are some uniforms that will probly not change they are set here
    glUniform1ui(FV_chunkSideVertex_uniformLocation, CHUNK_SIDE_VERTEXES);
    CLEAR_ERRORS();
    //--------------------------uniform locations of compute program--------
    glUseProgram(Planet::TerrainCompProgram);
    C_planetRadius_uniformLocation= glGetUniformLocation(TerrainCompProgram,"planetRadius");
    C_chunkSideVertex_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkSideVertex");

    C_chunkPos_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkPos");
    C_chunkSize_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkSize");
    C_chunkOrientation_uniformLocation= glGetUniformLocation(TerrainCompProgram,"chunkOrientation");
    CLEAR_ERRORS();
    //there are some uniforms that will probly not change they are set here
    glUniform1ui(C_chunkSideVertex_uniformLocation, CHUNK_SIDE_VERTEXES);
    CLEAR_ERRORS();

    //--------creatting  buffer for the compute engine--------------------
    glCreateBuffers(1,&Planet::planetTerrainCompOut);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER,Planet::planetTerrainCompOut);
    CLEAR_ERRORS();
    return 0;
}
void Chunk::CalculateChunkVertexes() {

    //setting unifroms
    glUniform2f(Planet::C_chunkPos_uniformLocation,relPos.x,relPos.y);
    glUniform1f(Planet::C_chunkSize_uniformLocation,size);
    glm::vec3 sideVec = Planet::FromSideIDToVector(side);
    glUniform3f(Planet::C_chunkOrientation_uniformLocation,sideVec.x,sideVec.y,sideVec.z);

    //dispatching comp shader
    glDispatchCompute(ceil((CHUNK_SIDE_VERTEXES*CHUNK_SIDE_VERTEXES)/DISPATCH_GROUP_SIZE)
        ,1,1);
    glMemoryBarrier(GL_BUFFER_UPDATE_BARRIER_BIT);

    //retriving the data
    vertexes = std::array<perVertexInf,CHUNK_SIDE_VERTEXES*CHUNK_SIDE_VERTEXES>();
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER,0,
        vertexes.size()*sizeof(perVertexInf),vertexes.data());

    hasCalculatedVertexes = true;

}
void Chunk::Draw() {
    //setting unifroms
    glUniform2f(Planet::FV_chunkPos_uniformLocation,relPos.x,relPos.y);
    glUniform1f(Planet::FV_chunkSize_uniformLocation,size);
    glm::vec3 sideVec = Planet::FromSideIDToVector(side);
    glUniform3f(Planet::FV_chunkOrientation_uniformLocation,sideVec.x,sideVec.y,sideVec.z);

    //setting  uplafing vertex data
    glBufferData(GL_ARRAY_BUFFER, vertexes.size() * sizeof(perVertexInf) , &vertexes, GL_STATIC_DRAW);
    //drawing
    glDrawElements(GL_TRIANGLES,Planet::IndicesNumber , GL_UNSIGNED_INT, nullptr);
}

glm::vec3 Planet::FromSideIDToVector(int sideID) {
    if (sideID==0)
    {return glm::vec3(1,0,0);}
    else if (sideID==1)
    {return glm::vec3(-1,0,0);}
    else if (sideID==2)
    {return glm::vec3(0,1,0);}
    else if (sideID==3)
    {return glm::vec3(0,-1,0);}
    else if (sideID==4)
    {return glm::vec3(0,0,1);}
    else if (sideID==5)
    {return glm::vec3(0,0,-1);}

}

//------------------using prevois function like draw or caluclate vertexes in other higer functions-------------------------

Planet::Planet(float radius, float MaxHeight):
transform(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1)),
sides(std::array<Chunk,6>{Chunk(0,radius,glm::vec2(0,0),this),
    Chunk(1,radius,glm::vec2(0,0),this),
    Chunk(2,radius,glm::vec2(0,0),this),
    Chunk(3,radius,glm::vec2(0,0),this),
    Chunk(4,radius,glm::vec2(0,0),this),
    Chunk(5,radius,glm::vec2(0,0),this)
})
{
    id = gEngine->GetNewUniqeId();
    gEngine->AddPlanet(this);
    maxHeight = MaxHeight;
}

Chunk::Chunk(int new_side, float new_size, glm::vec2 new_relPos, Planet *new_planet) {
    planet = new_planet;
    size = new_size;
    side = new_side;
    relPos = new_relPos;
    hasCalculatedVertexes = false;
    FindBoundingSphere();
}

void Planet::AjustToCameraPos(Camera *camera) {

    //prepering for potencial chunk creation
    glUseProgram(Planet::TerrainCompProgram);//using the comp progream
    glUniform1f(Planet::C_planetRadius_uniformLocation,transform.scale.vector.x);//setting unifroms that stay the same
    glBindBuffer(GL_SHADER_STORAGE_BUFFER,Planet::planetTerrainCompOut);//selecting output buffer

    for (int i=0;i<6;i++)
        sides[i].AjustToCameraPos(camera);
}
void Chunk::AjustToCameraPos(Camera *camera) {
    //check if chunk is visible if not none of the adicional stuff will need to be adressed
    isVisible = CanChunkBeSeen(camera);
    childrenVisible = false;
    //chunk is visible
    if (isVisible) {
        //we need to find out if its children should be displayed
        childrenVisible = ShouldChunkBeSubdivided(camera);
        //if yes are they present if not create them
        if (childrenVisible && children.empty())
            CreateChildren();
        //if they are visible and should be rendered they should be informed about that
        if (childrenVisible)
            for (int i=0;i<children.size();i++)
                children[i]->AjustToCameraPos(camera);
    }

    //calculating the vertexes if the chunk will be rendered
    if (isVisible && !hasCalculatedVertexes && !childrenVisible) {
        CalculateChunkVertexes();
    }
}
void Planet::Render() {
    ///binding values and uploadingunifroms that dosnt change across chunks in 1 planet
    glUseProgram(Planet::VertFragProgram);
    glUniform1f(Planet::FV_planetRadius_uniformLocation,transform.scale.vector.x);
    glUniformMatrix4fv(Planet::FV_cameraViewMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( gEngine->GetCamera()->GetViewMatrix(true)) );
    glUniformMatrix4fv(Planet::FV_cameraProjectionMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( gEngine->GetCamera()->GetProjectionMatrix(true)) );
    glUniformMatrix4fv(Planet::FV_planetTransformMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( transform.GetMatrix() )) ;

    //binfing VBO
    glBindBuffer(GL_ARRAY_BUFFER, Planet::planetVBO);
    //binding EBO
    glBindVertexArray(Planet::planetEBO);

    for (int i=0;i<6;i++)
        sides[i].Render();
}
void Chunk::Render() {

    if (isVisible ) {
        if (!childrenVisible)
            Draw();
        else {
            for (int i=0;i<children.size();i++)
                children[i]->Render();
        }
    }
}
//---------------------------------------- chunk cull determining functions---------------------
float Planet::GetRadius(){ return radius;}
int Planet::GetId(){ return id;}
glm::vec3 Chunk::GetRealPos(glm::vec2 RelPos) {
    float planetR = planet->GetRadius();
    glm::vec3 pos = glm::vec3(0,0,0);

    // 0 right(1,0,0); 1 left(-1,0,0);2 up (0,1,0); 3 down (0,-1,0); 4 front(0,0,1); 5 back (0,0,-1)
    if (side == 0) {
        pos = glm::vec3(planetR,RelPos.x,RelPos.y);
    }else if (side == 1) {
        pos = glm::vec3(-planetR,RelPos.x,RelPos.y);
    }else if (side == 2) {
        pos = glm::vec3(RelPos.x,planetR,RelPos.y);
    }else if (side == 1) {
        pos = glm::vec3(RelPos.x,-planetR,RelPos.y);;
    }else if (side == 1) {
        pos = glm::vec3(RelPos.x,RelPos.x,planetR);;
    }else if (side == 1) {
        pos = glm::vec3(RelPos.x,RelPos.y,-planetR);;
    }
    pos = glm::normalize(pos);
    return  pos * planetR;
}
void Chunk::FindBoundingSphere() {
    float planetR = planet->GetRadius();
    boundingSphereRelPos = GetRealPos(relPos); // its position is just the position of the chunk

    //r of the bounding sphere is the distnace between the 2 corners of the chunk but one side is max height
    glm::vec3 cor1 = GetRealPos(relPos+ glm::vec2(size/2,size/2)) * ((planetR+ planet->maxHeight)/ planetR);
    glm::vec3 cor2 = GetRealPos(relPos- glm::vec2(size/2,size/2));
    boundingSphereR =  glm::distance(cor1,cor2);
}
bool Chunk::CanChunkBeSeen(Camera* camera) {
    return true;
    return camera->IsBoundingSphereVisible(boundingSphereRelPos,boundingSphereR);
}
bool Chunk::ShouldChunkBeSubdivided(Camera* camera) {
    return false;
    bool shouldIt = glm::distance(
        planet->ToPlanetRelPos(*camera->GetPos())
        ,boundingSphereRelPos )
    <size * DISTANCE_LOAD_SUB_CHUNKS_MUL;
    bool isOnSmallestSize = size / CHUNK_SIDE_SUB_DEVISION <= SMALLEST_POSSIBLE_CHUNK_SIZE;
    return shouldIt && !isOnSmallestSize;
}
glm::vec3 Planet::ToPlanetRelPos(glm::vec3 RealPos) {
    glm::vec4 relPos = glm::inverse(transform.matrix) * glm::vec4(RealPos.x,RealPos.y,RealPos.z,1.0f);
    return glm::vec3(relPos.x,relPos.y,relPos.z);
}
void Chunk::CreateChildren()
{
    int subDivHalf = floor(CHUNK_SIDE_SUB_DEVISION/2);

    for (int x=-subDivHalf;x<subDivHalf;x++) {
        for (int y=-subDivHalf;y<subDivHalf;y++) {
            glm::vec2 relPosChange = glm::vec2(x* size /CHUNK_SIDE_SUB_DEVISION,
                                            y* size /CHUNK_SIDE_SUB_DEVISION );
            Chunk* new_child = new Chunk(side,
                                        size/CHUNK_SIDE_SUB_DEVISION,
                                        relPos +relPosChange ,
                                        planet);
            children.push_back(new_child);
        }
    }
}