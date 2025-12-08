
#include "FPVCamera.hpp"
#include <cmath>
#include <algorithm>

static Matrix4d perspective(double fovy, double aspect, double zNear, double zFar) {
    Matrix4d result;

    double tanHalfFovy = tan(fovy / 2.0);
    result(0, 0) = 1.0 / (aspect * tanHalfFovy);
    result(1, 1) = 1.0 / (tanHalfFovy);
    result(2, 2) = -(zFar + zNear) / (zFar - zNear);
    result(2, 3) = -1.0;
    result(3, 2) = -(2.0 * zFar * zNear) / (zFar - zNear);

    return result;
}

static Matrix4d lookAt(const Vector3d &eye, const Vector3d &center, const Vector3d &up)
{
    Vector3d  f = (center - eye).normalized();
    Vector3d  u = up.normalized();
    Vector3d  s = Vector3d::crossProduct(f, u).normalized();
    u = Vector3d::crossProduct(s, f);

    Matrix4d Result;
    Result(0, 0) = s.x();
    Result(1, 0) = s.y();
    Result(2, 0) = s.z();
    Result(0, 1) = u.x();
    Result(1, 1) = u.y();
    Result(2, 1) = u.z();
    Result(0, 2) =-f.x();
    Result(1, 2) =-f.y();
    Result(2, 2) =-f.z();
    Result(3, 0) = -Vector3d::dotProduct(s, eye);
    Result(3, 1) =-Vector3d::dotProduct(u, eye);
    Result(3, 2) = Vector3d::dotProduct(f, eye);
    return Result;
}

void FPVCamera::transform(const Matrix4d &mx, const Vector3d &center) {
    /*Vector3d diff = Vector3d(0, 0, 0) - center;
    m_position += diff;

    Vector4d cur_location(m_location.x(), _location.y(), _location.z(), 1);
    _location = (cur_location * mx).toVector3D() - diff;*/
}

std::shared_ptr<BaseObject> FPVCamera::clone() const
{
    return std::make_shared<FPVCamera>(*this);
}

Vector3d FPVCamera::getCenter() const {
    return m_position;
}

void FPVCamera::updateCenter() {
    //return _location;
}

Bbox3d FPVCamera::bbox() const
{
    return Bbox3d(m_position, m_position);
}

//FPVCamera::FPVCamera(const Vector3d& position, const Vector3d& up, double yaw, double pitch)
//{
//    position_ = position;
//
//    Front = Vector3d{0.0f, 0.0f, -1.0f};
//    WorldUp = up;
//    Yaw = yaw;
//    Pitch = pitch;
//
//    //rotation
//    m_transformation *= Transformation::getRotationMatrix({ Yaw, Pitch, 0 });
//
//    updateCameraVectors();
//}
//
//Matrix4d FPVCamera::getViewMatrix()
//{
//    Vector3d Position = m_position * Transformation::getMoveMatrix(position_);
//
//    auto gyro = transformation->getRotateData();
//    Yaw = std::clamp((double) gyro.x(), MIN_YAW, MAX_YAW);
//    Pitch = std::clamp((double) gyro.y(), MIN_PITCH, MAX_PITCH);
//
//    updateCameraVectors();
//
//    return lookAt(Position, Position + Front, Up);
//}
//
//Matrix4d FPVCamera::getProjectionMatrix()  const
//{
//    return perspective(qDegreesToRadians(75.0), aspect, zNear, zFar);
//}
//
//void FPVCamera::updateCameraVectors()
//{
//    Vector3d front(cos(qDegreesToRadians(Yaw)) * cos(qDegreesToRadians(Pitch)),
//                  sin(qDegreesToRadians(Pitch)),
//                  sin(qDegreesToRadians(Yaw)) * cos(qDegreesToRadians(Pitch)));
//
//    Front = front.normalized();
//
//    Right = Vector3d::crossProduct(Front, WorldUp).normalized();
//    Up = Vector3d::crossProduct(Right, Front).normalized();
//}
