#include "QtDrawer.hpp"
#include "Transform.hpp"
#include "exceptions.hpp"


QtDrawer::QtDrawer(const std::shared_ptr<QGraphicsScene> &scene) : m_scene(scene)
{
    m_image = std::shared_ptr<QImage>(new QImage(m_scene->width(), m_scene->height(), QImage::Format_RGB32));
    m_scene->setBackgroundBrush(QBrush(QColor(0, 0, 0)));
}

void QtDrawer::draw()
{
    QPixmap item(QPixmap::fromImage(*m_image));
    m_scene->addPixmap(item);
    for (const auto &line : m_lines)
        m_scene->addLine(line.first, QPen(line.second));
}

void QtDrawer::clear()
{
    m_lines.clear();
    m_scene->clear();
    m_image->fill(QColor(0, 0, 0));
}

void QtDrawer::addLine(const Point3D &point1, const Point3D &point2, const Color &color)
{
    m_lines.emplace_back(QLine(point1.x(), point1.y(), point2.x(), point2.y()), QColor(color.r, color.g, color.b));
}

void QtDrawer::addPoint(const Point3D &point, const Color &color)
{
    //std::lock_guard<std::mutex> lock{ m_mutex };
    m_image->setPixelColor(QPoint(point.x(), point.y()), QColor(color.r, color.g, color.b));
}

void QtDrawer::addPoly(const Poly &polygon, const Color &color)
{
    QPolygonF poly;
    for (const auto &point : polygon)
        poly.append(point.toPointF());
    // poly *= mtr;
    m_scene->addPolygon(poly, QPen(), QBrush(QColor(color.r, color.g, color.b)));
}

size_t QtDrawer::getHeight() const
{
    return m_scene->height();
}

size_t QtDrawer::getWidth() const
{
    return m_scene->width();
}
