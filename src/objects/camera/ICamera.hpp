#pragma once
#include "objects/BaseObject.hpp"
#include "Transform.hpp"

using ICameraPtr = std::shared_ptr<class ICamera>;
class ICamera : public BaseObject 
{
protected:
    friend class DrawVisitor;
public:
    ICamera() = default;
    ~ICamera() override = default;

    /*virtual Matrix4d getProjectionMatrix() const = 0;
    virtual Matrix4d getViewMatrix() = 0;*/
};
