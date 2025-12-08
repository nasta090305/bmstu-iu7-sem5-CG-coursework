#pragma once
#include "types.hpp"
#include <utility>

class BaseDrawer
{
public:
    BaseDrawer() = default;
    virtual ~BaseDrawer() = default;

    virtual void clear() = 0;
    virtual void draw() = 0;
    virtual void addLine(const Point3D &point1, const Point3D &point2, const Color &) = 0;
    virtual void addPoint(const Point3D &point, const Color &) = 0;
    virtual void addPoly(const Poly &polygon, const Color &) = 0;
    virtual size_t getHeight() const = 0;
    virtual size_t getWidth() const = 0;
};
