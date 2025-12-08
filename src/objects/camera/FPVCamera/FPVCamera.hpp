#pragma once
#include "objects/camera/ICamera.hpp"

class FPVCamera : public ICamera 
{
public:
    FPVCamera() = default;
    FPVCamera(const Vector3d &pos, const Vector3d &direction) : m_position(pos), m_direction(direction) {};
    ~FPVCamera() override = default;

    // BaseObject
    Point3D getCenter() const override;
    void updateCenter() override;
    Bbox3d bbox() const override;
    void transform(const Matrix4d &mx, const Vector3d &center) override;
    std::shared_ptr<BaseObject> clone() const override;
    
    // ICamera
    /*virtual Matrix4d getProjectionMatrix() const = 0;
    virtual Matrix4d getViewMatrix() = 0;*/
protected:
    Vector3d m_position{};
    Vector3d m_direction{};
};
