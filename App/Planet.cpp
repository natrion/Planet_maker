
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
    const GLint vnorDiff_location = glGetAttribLocation(Planet::VertFragProgram, "normalDiff");

    glGenVertexArrays(1, &Planet::planetVAO);
    glBindVertexArray(Planet::planetVAO);
    glEnableVertexAttribArray(vpos_location);
    glVertexAttribPointer(vpos_location, 1, GL_FLOAT, GL_FALSE,sizeof(perVertexInf), (void*)offsetof(perVertexInf, height));
    CLE
    glEnableVertexAttribArray(vnorDiff_location);
    glVertexAttribPointer(vnorDiff_location, 2, GL_FLOAT, GL_FALSE,sizeof(perVertexInf), (void*)offsetof(perVertexInf, normalDiff ));
    CLE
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
    if (Engine::MakeCompProgram(std::string(PLANET_NORMAL_TERRAIN_GENERATION_SHADER_PATH),Planet::TerrainNormalCompProgram) == -1)
        return -1;
    CLEAR_ERRORS();
    if (CreatePlanetVOB_VAB_EBO()== -1)
        return -1;
    CLEAR_ERRORS();
    if (FindPlanetUnifromLocationsAndBuffers() == -1)
        return -1;
    CLEAR_ERRORS();

}
int Planet::FindPlanetUnifromLocationsAndBuffers() {

    //vert frag uniforms
    glUseProgram(Planet::VertFragProgram);

    //--------------------------uniform locations of vertex and fragment program--------
    FV_cameraProjectionMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"cameraProjectionMatrix");
    FV_cameraViewMatrix_uniformLocation = glGetUniformLocation(VertFragProgram,"cameraViewMatrix");
    FV_planetTransformMatrix_uniformLocation= glGetUniformLocation(VertFragProgram,"planetTransformMatrix");

    //--------------------------------univarsal unifroms
    Planet::FindProgramsUniversalUniforms(Planet::VertFragProgram , 0);
    Planet::FindProgramsUniversalUniforms(Planet::TerrainCompProgram , 1);
    Planet::FindProgramsUniversalUniforms(Planet::TerrainNormalCompProgram , 2);
    CLEAR_ERRORS();

    //--------creatting  buffer for the compute engine--------------------
    glCreateBuffers(1,&Planet::planetTerrainCompBuffer);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER,Planet::planetTerrainCompBuffer);
    glBufferData(GL_SHADER_STORAGE_BUFFER,CHUNK_SIDE_VERTEXES * CHUNK_SIDE_VERTEXES * sizeof(perVertexInf),nullptr,GL_DYNAMIC_COPY);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,0,Planet::planetTerrainCompBuffer);

    CLEAR_ERRORS();
    return 0;
}


int Planet::FindProgramsUniversalUniforms(GLuint program, int uniUniformProgId) {

    glUseProgram(program);
    planetRadius_uniformLocation[uniUniformProgId]= glGetUniformLocation(program,"planetRadius");
    chunkSideVertex_uniformLocation[uniUniformProgId]= glGetUniformLocation(program,"chunkSideVertex");

    chunkPos_uniformLocation[uniUniformProgId]= glGetUniformLocation(program,"chunkPos");
    chunkSize_uniformLocation[uniUniformProgId]= glGetUniformLocation(program,"chunkSize");
    chunkOrientation_uniformLocation[uniUniformProgId]= glGetUniformLocation(program,"chunkOrientation");

    //universal constant unifroms will not change they are set on teh start here
    glUniform1ui(chunkSideVertex_uniformLocation[uniUniformProgId], CHUNK_SIDE_VERTEXES);
    return 1;
}
void Chunk::CalculateChunkVertexes() {


    if ( gEngine->totalStoredChunks > MAX_CHUNK_NUMBER_IN_CPU ) {
        Chunk* chunk =  gEngine->storedChunks.back();
        chunk->vertexes.clear();
        chunk->hasCalculatedVertexes = false;
        gEngine->storedChunks.pop_back();
        std::cout<<"chunk poped memori cleared"<<std::endl;

    }else {
        gEngine->totalStoredChunks++;
        std::cout<<"chunk Added:"<< gEngine->totalStoredChunks<< std::endl;
    }

    CLEAR_ERRORS();
    //setting unifroms
    glUseProgram(Planet::TerrainNormalCompProgram);
    glUniform2f(Planet::chunkPos_uniformLocation[2],relPos.x,relPos.y);
    glUniform1f(Planet::chunkSize_uniformLocation[2],size);
    glUniform1i(Planet::chunkOrientation_uniformLocation[2],side);
    CLEAR_ERRORS();

    glUseProgram(Planet::TerrainCompProgram);
    glUniform2f(Planet::chunkPos_uniformLocation[1],relPos.x,relPos.y);
    glUniform1f(Planet::chunkSize_uniformLocation[1],size);
    glUniform1i(Planet::chunkOrientation_uniformLocation[1],side);
    CLEAR_ERRORS();
    //dispatching comp shader
    glDispatchCompute(ceil((float(CHUNK_SIDE_VERTEXES)*float(CHUNK_SIDE_VERTEXES))/float(DISPATCH_GROUP_SIZE))
        ,1,1);
    CLEAR_ERRORS();
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    //dispatching normal comp shader
    glUseProgram(Planet::TerrainNormalCompProgram);
    glDispatchCompute(ceil((float(CHUNK_SIDE_VERTEXES)*float(CHUNK_SIDE_VERTEXES))/float(DISPATCH_GROUP_SIZE))
        ,1,1);
    CLEAR_ERRORS();
    glMemoryBarrier(GL_BUFFER_UPDATE_BARRIER_BIT);

    CLEAR_ERRORS();
    //retriving the data
    vertexes = std::vector<perVertexInf>();
    vertexes.resize(CHUNK_SIDE_VERTEXES*CHUNK_SIDE_VERTEXES);

    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER,0,
        vertexes.size()*sizeof(perVertexInf),vertexes.data());

    hasCalculatedVertexes = true;
    CLEAR_ERRORS();

    gEngine->storedChunks.push_front(this);
}

void Chunk::Draw() {
    if (!hasCalculatedVertexes)
            return;
    //setting unifroms
    glUniform2f(Planet::chunkPos_uniformLocation[0],relPos.x,relPos.y);
    glUniform1f(Planet::chunkSize_uniformLocation[0],size);
    glUniform1i(Planet::chunkOrientation_uniformLocation[0],side);

    //setting  uplafing vertex data
    glBufferData(GL_ARRAY_BUFFER, vertexes.size() * sizeof(perVertexInf) , vertexes.data(), GL_STATIC_DRAW);
    //drawing
    CLEAR_ERRORS();
    glDrawElements(GL_TRIANGLES,Planet::IndicesNumber , GL_UNSIGNED_INT, nullptr);
}


//------------------using prevois function like draw or caluclate vertexes in other higer functions-------------------------

Planet::Planet(float radius_in, float MaxHeight_in):radius(radius_in),
transform(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1)),
sides(std::array<Chunk,6>{Chunk(0,radius_in*2,glm::vec2(0,0),this),
    Chunk(1,radius_in*2,glm::vec2(0,0),this),
    Chunk(2,radius_in*2,glm::vec2(0,0),this),
    Chunk(3,radius_in*2,glm::vec2(0,0),this),
    Chunk(4,radius_in*2,glm::vec2(0,0),this),
    Chunk(5,radius_in*2,glm::vec2(0,0),this)
})
{
    id = gEngine->GetNewUniqeId();
    gEngine->AddPlanet(this);
    maxHeight = MaxHeight_in;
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
    glBindBuffer(GL_SHADER_STORAGE_BUFFER,Planet::planetTerrainCompBuffer);//selecting output buffer

    //setting unifroms that stay the same
    glUseProgram(Planet::TerrainCompProgram);
    glUniform1f(Planet::planetRadius_uniformLocation[1],radius);

    glUseProgram(Planet::TerrainNormalCompProgram);
    glUniform1f(Planet::planetRadius_uniformLocation[2],radius);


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
    glUniform1f(Planet::planetRadius_uniformLocation[0],radius);
    glUniformMatrix4fv(Planet::FV_cameraViewMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( gEngine->GetCamera()->GetViewMatrix(true)) );
    glUniformMatrix4fv(Planet::FV_cameraProjectionMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( gEngine->GetCamera()->GetProjectionMatrix(true)) );
    glUniformMatrix4fv(Planet::FV_planetTransformMatrix_uniformLocation ,1,GL_FALSE,  glm::value_ptr( transform.GetMatrix() )) ;

    //binfing EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,Planet::planetEBO );
    //binding VAB
    glBindVertexArray(Planet::planetVAO);
    //binding VBO
    glBindBuffer(GL_ARRAY_BUFFER,Planet::planetVBO );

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

    // 0 ); 1 left;2 up ; 3 down ; 4 front; 5 back
    if(side== 0)
        pos = glm::vec3(planetR,RelPos.y,RelPos.x);
    else if(side== 1)
        pos =  glm::vec3(-planetR,RelPos.x,RelPos.y);
    else if(side== 2 )
        pos = glm::vec3(RelPos.x,planetR,RelPos.y);
    else if(side == 3)
        pos =glm::vec3(RelPos.y,-planetR,RelPos.x);
    else if(side == 4)
        pos =glm::vec3(RelPos.y,RelPos.x,planetR);
    else if(side == 5)
        pos =glm::vec3(RelPos.x,RelPos.y,-planetR);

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
    const bool seenWithCulling = camera->IsBoundingSphereVisible(boundingSphereRelPos,boundingSphereR);

    const glm::vec3 relCameraPos =  planet->ToPlanetRelPos(*camera->GetPos());

    const float chunkDistance = glm::distance(relCameraPos,boundingSphereRelPos);

    const float PlanetRadius = planet->GetRadius();
    const float PlayerHeight =glm::distance(glm::vec3(0,0,0),relCameraPos)- PlanetRadius ;

    const float horizontDistance = sqrt((PlayerHeight+PlanetRadius) * (PlayerHeight+PlanetRadius) - PlanetRadius*PlanetRadius);

    const bool isNotOverHorizont =  chunkDistance  < horizontDistance+boundingSphereR;
    return seenWithCulling && isNotOverHorizont;
}
bool Chunk::ShouldChunkBeSubdivided(Camera* camera) {
    float distance =  glm::distance(
        planet->ToPlanetRelPos(*camera->GetPos())
        ,boundingSphereRelPos );
    bool shouldIt =distance <size * DISTANCE_LOAD_SUB_CHUNKS_MUL;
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

    for (int x=-subDivHalf;x<subDivHalf+1;x++) {
        for (int y=-subDivHalf;y<subDivHalf+1;y++) {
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