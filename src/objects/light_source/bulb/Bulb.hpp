#pragma once
#include "objects/light_source/BaseLightSource.hpp"

class LightSource : public ISource
{
protected:
    friend class DrawVisitor;
public:
    LightSource() {};
    virtual ~LightSource() override = default;

    virtual Vector3d getColor() const;
    virtual double getIntensity() const;
};
