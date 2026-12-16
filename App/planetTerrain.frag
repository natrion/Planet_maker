#version 330
uniform mat4 planetTransfromMatrix;
uniform mat4 cameraProjectionMatrix;
uniform float planetRadius;

uniform vec2 chunkPos;
uniform float chunkSize;
uniform vec3 chunkOrientation;

in float height;
out vec2 uvOut;

void main()
{
    gl_Position = MVP * vec4(vPos, 0.0, 1.0);
    uvOut = uvIn;
}