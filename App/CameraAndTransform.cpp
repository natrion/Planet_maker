
#include "Engine.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/gtx/io.hpp"
//----------Get function ---------------------------------

glm::vec3* Camera::GetPos()
{
    return &pos;
}
glm::vec3* Camera::GetRot()
{
    return &rot;
}
glm::mat4& Camera::GetProjectionMatrix(bool isForGPUDrawing)
{
    if (!isForGPUDrawing || !HasTestingCamera)
        return projectionMatrix;
    else
        return testingCamera->projectionMatrix;

}
glm::mat4& Camera::GetViewMatrix(bool isForGPUDrawing)
{
    if (!isForGPUDrawing || !HasTestingCamera)
        return viewMatrix;
    else
        return testingCamera->viewMatrix;
}
//-------- matrix creation---------------------
void Camera::CreateProjectionMatrix() {

    if (!isOrthographic) {
        glm::ivec2* viewportSize = gEngine->GetWiewportSize();
        float aspectRatio = (float)viewportSize->x / (float)viewportSize->y;
        projectionMatrix = glm::perspective(glm::radians(fov),aspectRatio,nearPlane,farPlane);
    }else {
        glm::ivec2* viewportSize = gEngine->GetWiewportSize();
        float aspectRatioX = (float)viewportSize->x / (float)viewportSize->y;
        glm::vec2 orthoSize = glm::vec2(sqrt(orthographicSize*aspectRatioX),
            sqrt(orthographicSize/aspectRatioX));
        projectionMatrix = glm::ortho(-orthoSize.x/2,orthoSize.x/2,
                            -orthoSize.y/2,orthoSize.y/2,
                            nearPlane,farPlane);
    }
}
void Camera::CreateViewMatrix() {
    glm::quat Rotation = glm::quat(glm::radians(rot));
    glm::vec3 Forward = Rotation * glm::vec3(0, 0, -1);
    glm::vec3 Up      = Rotation * glm::vec3(0, 1, 0);
    viewMatrix = glm::lookAt(pos,pos + Forward,Up);
}


//-------------------inicializes camera------------
Camera::Camera(glm::vec3 new_pos,glm::vec3 new_rot,float new_nearPlane, float new_farPlane,float new_fov,float new_orthographicSize,bool new_isOrthographic)
{
    testingCamera =  nullptr;
    HasTestingCamera = false;

    isOrthographic = new_isOrthographic;
    nearPlane = new_nearPlane;
    farPlane = new_farPlane;
    if (new_isOrthographic)
        orthographicSize = new_orthographicSize;
    else
        fov = new_fov;

    pos = new_pos;
    rot = new_rot;
    CreateProjectionMatrix();
    CreateViewMatrix();
}
//-------------------camera change-------------------
//first cahnges the camera inf and then changes the matrix
void Camera::UpdateCamera() {
    CreateProjectionMatrix();
    CreateViewMatrix();
    CreateFrustum();
}
void Camera::MoveTo(glm::vec3 newPos) {
    pos = newPos;
    CreateViewMatrix();
    CreateFrustum();
}
void Camera::RotateTo(glm::vec3 newRot) {
    rot = newRot;
    CreateViewMatrix();
    CreateFrustum();
}
void Camera::ChangeToPerspective(float new_nearPlane, float new_farPlane,float new_fov) {
    isOrthographic = false;
    nearPlane = new_nearPlane;
    farPlane = new_farPlane;
    fov = new_fov;
    CreateProjectionMatrix();
    CreateFrustum();
}
void Camera::ChangeToorthOgraphic(float new_orthographicSize,float new_nearPlane, float new_farPlane) {
    isOrthographic = true;
    nearPlane = new_nearPlane;
    farPlane = new_farPlane;
    orthographicSize = new_orthographicSize;
    CreateProjectionMatrix();
    CreateFrustum();
}
//-----frustum plane creating and culling CreateFrustumPlanes----
void Camera::CreateFrustum() {
    glm::mat4 vp = projectionMatrix * viewMatrix;

    glm::vec4 r0 = glm::row(vp, 0);
    glm::vec4 r1 = glm::row(vp, 1);
    glm::vec4 r2 = glm::row(vp, 2);
    glm::vec4 r3 = glm::row(vp, 3);

    frustum = {
        r3 + r0, // Left
        r3 - r0, // Right
        r3 + r1, // Bottom
        r3 - r1, // Top
        r3 + r2, // Near
        r3 - r2  // Far
    };
    for (auto& frustum : frustum)
    {
        frustum /= glm::length(glm::vec3(frustum));
    }
}

bool Camera::IsBoundingSphereVisible(glm::vec3 pos,float radius) {

    for (auto& frustumPlane : frustum) {
        float signedDistance = glm::dot(glm::vec3(frustumPlane), pos)+ frustumPlane.w;
        if (signedDistance < -radius)
            return false;
    }
    return true;
}

//----------------------------------------------------------------Transforms----------------------------

glm::mat4 Transform::GetMatrix() {
    return matrix;
}
Transform::TransfromVector& Transform::TransfromVector::operator=(glm::vec3 newVec) {
    vector = newVec;
    transform->CreateMatrix();
    return *this;
}
Transform::TransfromVector::operator glm::vec3()
{
    return vector;
}

void Transform::CreateMatrix() {
    matrix = glm::mat4(1.0f);

    matrix = glm::translate(matrix, pos.vector);

    matrix = glm::rotate(matrix, glm::radians(rot.vector.x), glm::vec3(1, 0, 0));
    matrix = glm::rotate(matrix, glm::radians(rot.vector.y), glm::vec3(0, 1, 0));
    matrix = glm::rotate(matrix, glm::radians(rot.vector.z), glm::vec3(0, 0, 1));

    matrix = glm::scale(matrix, scale.vector);
}
Transform::Transform(glm::vec3 new_pos,glm::vec3 new_rot,glm::vec3 new_scale)
                    : pos(this, new_pos),
                      rot(this, new_rot),
                      scale(this, new_scale)
{
    CreateMatrix();
}
Transform::TransfromVector::TransfromVector(Transform* new_transform,glm::vec3 new_vector ) {
    vector = new_vector;
    new_transform = transform;
}
