#pragma once
#include "BaseAnimation.hpp"
#include "types.hpp"
#include "Transform.hpp"
#include "objects_ids.hpp"

class EllipseAnimation 
    : public CAnimation<EllipseAnimation, eAnimationIds::ellipse>
{
public:
    EllipseAnimation() = default;
    EllipseAnimation(float angle1, float angle2, float radius, float speed)
    {}
    virtual bool animate(BaseObjectPtr obj) const override
    {
        /*auto mtx = Transformation::getRotationMatrix(Vector3d(m_angle_x / 2, m_angle_y / 2, 0));
        auto &obj_mtx = obj->getTransformMatrix();
        obj_mtx *= mtx;*/
        return true;
    }

    virtual bool update() override
    {
        return true;
        // m_angle += Vector3d(1, 1, 1);
    }

    float getAngleX() const { return m_angle_x; };
    float getAngleY() const { return m_angle_y; };
    float getRa() const { return m_ra; };
    float getRb() const { return m_rb; };
    float getSpeed() const { return m_speed; };
    Point3D getCenter() const { return m_center; };

    void setAngleX(float param) { m_angle_x = param; };
    void setAngleY(float param) { m_angle_y = param; };
    void setRa(float param) { m_ra = param; };
    void setRb(float param) { m_rb = param; };
    void setSpeed(float param) { m_speed = param; };
    void setCenter(Point3D param) {m_center = param; };

protected:
    float m_angle_x;
    float m_angle_y;
    float m_ra;
    float m_rb;
    float m_speed;
    Point3D m_center;
};