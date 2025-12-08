#pragma once
#include "objects/BaseObject.hpp"
#include "Transform.hpp"

using ISourcePtr = std::shared_ptr<class ISource>;
class ISource : virtual public BaseObject 
{
protected:
    friend class DrawVisitor;
public:
    ISource() {};
    virtual ~ISource() override = default;

    virtual Vector3d getColor() const = 0;
    virtual double getIntensity() const = 0;
    // Matrix4d getTransformMatrix() const {return transformation->getResultMatrix(); };

protected:
    Point3D m_location{};
    Vector3d m_color{};
    double m_intensity{};
    // std::shared_ptr<Transformation> transformation{};

    // virtual Matrix4d getViewMatrix() = 0;
    // virtual Matrix4d getProjectionMatrix()  const = 0;
};
