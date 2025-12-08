#include "types.hpp"


Bbox3d Poly::bbox() const
{
    const auto [ymin, ymax] = std::minmax_element(begin(), end(), [](const Poly::value_type &a, const Poly::value_type &b) {return a.y() < b.y(); });
    const auto [xmin, xmax] = std::minmax_element(begin(), end(), [](const Poly::value_type &a, const Poly::value_type &b) {return a.x() < b.x(); });
    const auto [zmin, zmax] = std::minmax_element(begin(), end(), [](const Poly::value_type &a, const Poly::value_type &b) {return a.z() < b.z(); });
    return Bbox3d(xmin->x(), ymin->y(), zmin->z(), xmax->x(), ymax->y(), zmax->z());
}

Vector3d Poly::normal() const
{
    if (size() == 3)
    {
        const auto U = this->at(1) - this->at(0);
        const auto V = this->at(2) - this->at(0);

        Vector3d result{ 0, 0, 0 };
        result.setX((U.y() * V.z()) - (U.z() * V.y()));
        result.setY((U.z() * V.x()) - (U.x() * V.z()));
        result.setZ((U.x() * V.y()) - (U.y() * V.x()));
        return result;
    }

    Vector3d result{ 0, 0, 0 };
    for (size_t i = 0; i < size() - 1; i++)
    {
        const auto cur = this->at(i);
        const auto next = this->at(i + 1);

        result.setX(result.x() + ((cur.y() - next.y()) * (cur.z() + next.z())));
        result.setY(result.y() + ((cur.z() - next.z()) * (cur.x() + next.x())));
        result.setZ(result.z() + ((cur.x() - next.x()) * (cur.y() + next.y())));
    }
    return result;
}

small_vector<Point3D> Poly::get_intersections(int y) const
{
    small_vector<Point3D> intersections;
    for (size_t i = 0; i < size(); i++)
    {
        const size_t j = (i + 1) % size();
        if ((((*this)[i].y() <= y && (*this)[j].y() >= y) || ((*this)[i].y() > y && (*this)[j].y() <= y)) && ((*this)[i].y() != (*this)[j].y()))
        {
            const float _y = (y - (*this)[i].y()) / ((*this)[j].y() - (*this)[i].y());
            const float x = (*this)[i].x() + _y * ((*this)[j].x() - (*this)[i].x());
            const float z = (*this)[i].z() + _y * ((*this)[j].z() - (*this)[i].z());

            intersections.push_back(Point3D(x, y, z));
        }
    }
    std::ranges::sort(std::ranges::begin(intersections), std::ranges::end(intersections), [](const auto &a, const auto &b) {return a.x() < b.x(); });
    return intersections;
}
// TODO: for_each_pixel(f, bbox window)
void Poly::for_each_pixel(const std::function<void(int, int, float)> &f) const
{
    const Bbox3d box = bbox();
    for (int y = box.ymin; y < box.ymax + 1; y++)
    {
        const auto intersections = get_intersections(y);
        if (intersections.size() != 2) [[unlikely]]
            continue;
        const auto &p1 = intersections[0];
        const auto &p2 = intersections[1];
        for (int x = static_cast<int>(std::ceil(p1.x())); x <= static_cast<int>(std::floor(p2.x())); x++)
        {
            const float z = ((x - p1.x()) * (p2.z() - p1.z())) / (p2.x() - p1.x()) + p1.z();
            std::invoke(f, x, y, z);
        }
    }
}

Poly Poly::operator*(const Matrix4d &vec) const {
    const auto _tmp = *this | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex * vec); });
    auto res = Poly(std::ranges::begin(_tmp), std::ranges::end(_tmp));
    res.setColor(this->getColor());
    return res;
}

Poly &Poly::operator*=(const Matrix4d &vec) {
    *this = this->operator*(vec);
    return *this;
}

Poly Poly::operator+(const Vector3d &vec) const {
    const auto _tmp = *this | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex + vec); });
    auto res = Poly(std::ranges::begin(_tmp), std::ranges::end(_tmp));
    res.setColor(this->getColor());
    return res;
}
Poly &Poly::operator+=(const Vector3d &vec) {
    *this = this->operator+(vec);
    return *this;
}

Poly Poly::operator-(const Vector3d &vec) const {
    const auto _tmp = *this | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex - vec); });
    auto res = Poly(std::ranges::begin(_tmp), std::ranges::end(_tmp));
    res.setColor(this->getColor());
    return res;
}
Poly &Poly::operator-=(const Vector3d &vec) {
    *this = this->operator-(vec);
    return *this;
}

void Poly::setColor(const Color &color) { m_color = color; }
Color Poly::getColor() const { return m_color; }


Mesh::MeshIterator::MeshIterator(const Type &other) : m_polygons(other.m_polygons), m_vertices(other.m_vertices) {};
Mesh::MeshIterator::MeshIterator(const Mesh &mesh) : m_polygons(mesh.m_polygons), m_vertices(mesh.m_vertices) {};

const Mesh::MeshIterator::value_type Mesh::MeshIterator::operator*() const {

    const auto &vertices = m_vertices/*.lock()*/;
    const auto &poly = m_polygons/*.lock()*/->at(m_id);
    const auto tmp = poly | std::views::transform([vertices](const auto &i) {return vertices->at(i); });
    value_type result(std::ranges::begin(tmp), std::ranges::end(tmp));
    result.setColor(poly.getColor());
    return result;
}

const Mesh::MeshIterator &Mesh::MeshIterator::operator[](int j) const { return *(this + j); }
Mesh::MeshIterator::operator bool() const {return (m_id < m_polygons/*.lock()*/->size()) && (m_id >= 0);}
Mesh::MeshIterator &Mesh::MeshIterator::operator++() { ++(m_id); return *this; }
Mesh::MeshIterator Mesh::MeshIterator::operator++(int) { ++(m_id); return *this; }
Mesh::MeshIterator &Mesh::MeshIterator::operator--() { if (m_id == 0) { throw std::exception("MeshIter"); } (m_id)--; return *this; }
Mesh::MeshIterator Mesh::MeshIterator::operator--(int) { if (m_id == 0) { throw std::exception("MeshIter"); } (m_id)--; return *this; }
Mesh::MeshIterator &Mesh::MeshIterator::operator+=(int j) { if ((j < 0) && ((-j) > m_id)) { throw std::exception("MeshIter"); } (m_id) += j; return *this; }
Mesh::MeshIterator &Mesh::MeshIterator::operator-=(int j) { if (j > m_id) { throw std::exception("MeshIter"); } (m_id) -= j; return *this; }
Mesh::MeshIterator Mesh::MeshIterator::operator+(size_t x) const { Type tmp(*this); tmp += x; return tmp; }
Mesh::MeshIterator Mesh::MeshIterator::operator-(size_t x) const { Type tmp(*this); tmp -= x; return tmp; }
Mesh::MeshIterator::difference_type Mesh::MeshIterator::operator-(Mesh::MeshIterator::Type j) const { return m_id - j.m_id; }


Mesh::Mesh()
{
    m_vertices = std::make_shared<vbase>();
    m_polygons = std::make_shared<pbase>();
};

Mesh::Mesh(const vbase &vertices, const pbase &polys) : m_vertices(std::make_shared<vbase>(vertices)), m_polygons(std::make_shared<pbase>(polys))
{
    for (const auto &vertex : vertices)
        updateBbox(vertex);
}

void Mesh::updateBbox(const Vertex &vertex)
{
    m_bbox.xmax = std::max(m_bbox.xmax, vertex.x());
    m_bbox.xmin = std::min(m_bbox.xmin, vertex.x());
    m_bbox.ymax = std::max(m_bbox.ymax, vertex.y());
    m_bbox.ymin = std::min(m_bbox.ymin, vertex.y());
    m_bbox.zmax = std::max(m_bbox.zmax, vertex.z());
    m_bbox.zmin = std::min(m_bbox.zmin, vertex.z());
}

void Mesh::add_vertex(const Vertex &vertex) { 
    m_vertices->push_back(vertex);
    updateBbox(vertex);
};
/*
void Mesh::add_vertex(auto &&vertices) {
    m_vertices->insert(std::end(*m_vertices), std::begin(vertices), std::end(vertices));
    for (const auto &vertex : vertices)
        updateBbox(vertex);
};*/

Mesh::vbase Mesh::get_vertices() const { return *m_vertices; };

void Mesh::add_polygon(const PolyIds &poly) { m_polygons->push_back(poly); };

PolyIds Mesh::get_polygon(size_t i) const { return m_polygons->at(i); };

void Mesh::set_polygon(size_t i, const PolyIds &poly) { m_polygons->at(i) = poly; }

Mesh::pbase Mesh::get_polygons() const { return *m_polygons; };

size_t Mesh::size() const { return m_polygons->size(); };

size_t Mesh::n_vertices() const { return m_vertices->size(); }

Bbox3d Mesh::bbox() const { return m_bbox; }

Mesh Mesh::operator*(const Matrix4d &vec) const {
    const auto _tmp = *m_vertices | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex * vec); });
    return Mesh(vbase(std::ranges::begin(_tmp), std::ranges::end(_tmp)), *m_polygons);
}

Mesh &Mesh::operator*=(const Matrix4d &vec) {
    *this = this->operator*(vec);
    return *this;
}

Mesh Mesh::operator+(const Vector3d &vec) const {
    const auto _tmp = *m_vertices | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex + vec); });
    return Mesh(vbase(std::ranges::begin(_tmp), std::ranges::end(_tmp)), *m_polygons);
}

Mesh &Mesh::operator+=(const Vector3d &vec) {
    *this = this->operator+(vec);
    return *this;
}

Mesh Mesh::operator-(const Vector3d &vec) const {
    const auto _tmp = *m_vertices | std::views::transform([vec](const Vertex &vertex) {return Vertex(vertex - vec); });
    return Mesh(vbase(std::ranges::begin(_tmp), std::ranges::end(_tmp)), *m_polygons);
}

Mesh &Mesh::operator-=(const Vector3d &vec) {
    *this = this->operator-(vec);
    return *this;
}

Mesh::MeshIterator Mesh::begin() const { return MeshIterator(*this); };

Mesh::MeshIterator Mesh::end() const { return MeshIterator(*this) + m_polygons->size(); }
