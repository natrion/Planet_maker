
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
out vec2 uv;

vec3 FindVertexPos(int vertexID,uint chunkSideVertex,vec2 chunkPos,float chunkSize, vec3 chunkOrientation,float planetRadius)
{
    //geting x and y id of vertex insade of the plane
    ivec2 vertexPosInPlane = ivec2(vertexID%int(chunkSideVertex),floor(vertexID/int(chunkSideVertex)));

    //getting cube side position insade of the teortical cube
    vec2 CubPlainPos = chunkPos + (vec2(vertexPosInPlane.x,vertexPosInPlane.y )/float(chunkSideVertex)) * chunkSize;

    //getting the pos of the vertex but pretendinf g that the sphere is a cube
    vec3 cubePos =chunkOrientation== vec3(1,0,0) ?  vec3(planetRadius,CubPlainPos.x,CubPlainPos.y): vec3(0,0,0)//X
    +chunkOrientation== vec3(-1,0,0) ?  vec3(-planetRadius,CubPlainPos.x,CubPlainPos.y): vec3(0,0,0)//-X
    +chunkOrientation== vec3(0,1,0) ?  vec3(CubPlainPos.x,planetRadius,CubPlainPos.y): vec3(0,0,0)//Y
    +chunkOrientation== vec3(0,-1,0) ?  vec3(CubPlainPos.x,-planetRadius,CubPlainPos.y): vec3(0,0,0)//-Y
    +chunkOrientation== vec3(0,0,1) ?  vec3(CubPlainPos.x,CubPlainPos.y,planetRadius): vec3(0,0,0)//Z
    +chunkOrientation== vec3(0,0,-1) ?  vec3(CubPlainPos.x,CubPlainPos.y,-planetRadius): vec3(0,0,0);//-Z

    //returning the actual point on the sphere(planet)
    return  cubePos;//normalize(cubePos)* planetRadius;
}
void main()
{
    vec3 spherePos = FindVertexPos(gl_VertexID, chunkSideVertex, chunkPos, chunkSize,  chunkOrientation, planetRadius);
    vec3 PlanetPos = spherePos*  ((planetRadius+height) / planetRadius);

    gl_Position = cameraProjectionMatrix * cameraViewMatrix * planetTransformMatrix * vec4(PlanetPos, 1.0);
    uv = vec2(gl_VertexID%int(chunkSideVertex),floor(gl_VertexID/int(chunkSideVertex)));
}
