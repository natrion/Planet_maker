
#version 330
uniform mat4 cameraViewMatrix;
uniform mat4 cameraProjectionMatrix;
uniform mat4 planetTransformMatrix;
uniform float planetRadius;

uniform vec2 chunkPos;
uniform float chunkSize;
// 0 right; 1 left;2 up ; 3 down ; 4 front; 5 back ;
uniform int chunkOrientation;
uniform uint chunkSideVertex;

in float height;
in vec3 normalDiff;

out vec2 uv;
out vec3 normal;

vec3 FindVertexPos(int vertexID,uint chunkSideVertex,vec2 chunkPos,float chunkSize, int chunkOrientation,float planetRadius)
{
    //geting x and y id of vertex insade of the plane
    ivec2 vertexPosInPlane = ivec2(vertexID%int(chunkSideVertex),floor(vertexID/int(chunkSideVertex)));
    vec2 posInPlane = vec2(vertexPosInPlane.x,vertexPosInPlane.y )/float(chunkSideVertex-1u) - vec2(0.5,0.5);

    //getting cube side position insade of the teortical cube
    vec2 CubPlainPos = chunkPos + posInPlane * chunkSize;

    //getting the pos of the vertex but pretendinf g that the sphere is a cube
    vec3 cubePos = vec3(0,0,0);

    if(chunkOrientation== 0)
    cubePos = vec3(planetRadius,CubPlainPos.y,CubPlainPos.x);
    else if(chunkOrientation== 1)
    cubePos =  vec3(-planetRadius,CubPlainPos.x,CubPlainPos.y);
    else if(chunkOrientation== 2 )
    cubePos = vec3(CubPlainPos.x,planetRadius,CubPlainPos.y);
    else if(chunkOrientation == 3)
    cubePos =vec3(CubPlainPos.y,-planetRadius,CubPlainPos.x);
    else if(chunkOrientation == 4)
    cubePos =vec3(CubPlainPos.y,CubPlainPos.x,planetRadius);
    else if(chunkOrientation == 5)
    cubePos =vec3(CubPlainPos.x,CubPlainPos.y,-planetRadius);

    //returning the actual point on the sphere(planet)
    return  normalize(cubePos)* planetRadius;
}
void main()
{
    vec3 spherePos = FindVertexPos(gl_VertexID, chunkSideVertex, chunkPos, chunkSize,  chunkOrientation, planetRadius);
    vec3 PlanetPos = spherePos*  ((planetRadius+height) / planetRadius);

    gl_Position = cameraProjectionMatrix * cameraViewMatrix * planetTransformMatrix * vec4(PlanetPos, 1.0);

    //calculating uv
    ivec2 vertexPosInPlane = ivec2(gl_VertexID%int(chunkSideVertex),floor(gl_VertexID/int(chunkSideVertex)));
    vec2 posInPlane = vec2(vertexPosInPlane.x,vertexPosInPlane.y )/float(chunkSideVertex-1u) - vec2(0.5,0.5);

    uv = (chunkPos + posInPlane * chunkSize) /  planetRadius;
    normal = normalDiff;
}
