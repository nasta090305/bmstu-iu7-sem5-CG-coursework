#pragma once
#include <memory>
#include <QGraphicsScene>

#include "drawer/BaseDrawer.hpp"

class QtDrawer : public BaseDrawer
{
public:
    QtDrawer() = delete;
    explicit QtDrawer(const std::shared_ptr<QGraphicsScene> &scene);

    virtual void clear() override;
    virtual void draw() override;
    virtual void addLine(const Point3D &point1, const Point3D &point2, const Color &) override;
    virtual void addPoint(const Point3D &point, const Color &) override;
    virtual void addPoly(const Poly &polygon, const Color &) override;
    virtual size_t getHeight() const override;
    virtual size_t getWidth() const override;

private:
    mutable std::mutex m_mutex{};
    std::shared_ptr<QGraphicsScene> m_scene;
    std::shared_ptr<QImage> m_image;
    std::vector<std::pair<QLineF, QColor>> m_lines;
};