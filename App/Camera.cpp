
#include "Engine.h"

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

vec3* Camera::GetCameraPos()
{
    return &pos;
}
vec3* Camera::GetCameraRot()
{
    return &rot;
}
mat4x4* Camera::GetCameraProjectionMatrix()
{
    return &projectionMatrix;
}
mat4x4* Camera::GetWiewMatrix()
{
    return &viewMatrix;
}

/*
vec3 pos;
vec3 rot;
float nearPlane;
float farPlane;
float fov;
float tartingPlaneSize ;
mat4x4 projectionMatrix;*/

/*

class Camera
{
public:

//-------------------inicializes camera------------
Camera(vec3 pos,vec3 rot,float nearPlane, float farPlane,float fov,float orthographicSize,bool isOrthographic);

//-------------------camera change-------------------
//first cahnges the camera inf and then changes the matrix
void MoveTo(vec3 pos);
void RotateTo(vec3 rot);
void ChangeToPerspective(float nearPlane, float farPlane,float fov);
void ChangeToorthOgraphic(float orthographicSize,float nearPlane, float farPlane);
//all of mthese also changes wiew matrix and projection matrix

//--------------get functions------------------
vec3* GetPos();
vec3* GetRot();

mat4x4* GetProjectionMatrix();
mat4x4* GetWiewMatrix();
private:
vec3 pos;
vec3 rot; / eurel angles in degrees

float nearPlane;
float farPlane;
float fov;// in degrees
float orthographicSize;
bool isOrthographic;

mat4x4 projectionMatrix;
mat4x4 viewMatrix;

void CreateProjectionMatrix();
void CreateViewMatrix();
};

*/