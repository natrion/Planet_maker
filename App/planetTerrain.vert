
#version 330
uniform mat4 cameraViewMatrix;
uniform mat4 cameraProjectionMatrix;
uniform mat4 planetTransformMatrix;
uniform float planetRadius;

uniform vec2 chunkPos;
uniform float chunkSize;
uniform vec3 chunkOrientation;
uniform uint chunkSideVertex;

in float height;
out vec2 uvOut;

void main()
{
    vec3 spherePos = FindVertexPos(gl_VertexID, chunkSideVertex, chunkPos, chunkSize,  chunkOrientation, planetRadius);
    vec3 PlanetPos = normalize(cubePos)* (planetRadius+height);

    gl_Position = cameraProjectionMatrix * cameraViewMatrix * objectTransformMatrix * vec4(PlanetPos, 1.0);
    uvOut = uvIn;
}

vec3 FindVertexPos(int vertexID,int chunkSideVertex,vec2 chunkPos,float chunkSize, vec3 chunkOrientation,float planetRadius)
{
    //geting x and y id of vertex insade of the plane
    ivec2 vertexPosInPlane = ivec2(vertexID%chunkSideVertex,floor(vertexID/chunkSideVertex));

    //getting cube side position insade of the teortical cube
    vec2 CubPlainPos = chunkPos + vertexPosInPlane * chunkSize;

    //getting the pos of the vertex but pretendinf g that the sphere is a cube
    vec3 cubePos =chunkOrientation== vec3(1,0,0) ?  vec3(planetRadius,CubPlainPos.x,CubPlainPos.y): vec3(0,0,0);//X
    +chunkOrientation== vec3(-1,0,0) ?  vec3(-planetRadius,CubPlainPos.x,CubPlainPos.y): vec3(0,0,0);//-X
    +chunkOrientation== vec3(0,1,0) ?  vec3(CubPlainPos.x,planetRadius,CubPlainPos.y): vec3(0,0,0);//Y
    +chunkOrientation== vec3(0,-1,0) ?  vec3(CubPlainPos.x,-planetRadius,CubPlainPos.y): vec3(0,0,0);//-Y
    +chunkOrientation== vec3(0,0,1) ?  vec3(CubPlainPos.x,CubPlainPos.y,planetRadius): vec3(0,0,0);//Z
    +chunkOrientation== vec3(0,0,-1) ?  vec3(CubPlainPos.x,CubPlainPos.y,-planetRadius): vec3(0,0,0);//-Z

    //returning the actual point on the sphere(planet)
    return  normalize(cubePos)* planetRadius;
}