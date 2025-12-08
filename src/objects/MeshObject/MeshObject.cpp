#include "MeshObject.hpp"

/*GenCurve::GenCurve(std::vector<Vertex>& points)
{
    if (this->size() != points.size())
        return;
    for (size_t i = 0; i < this->size(); i++)
        (*this)[i] = points[i];
}*/

GenCurve GenCurve::operator*(const Matrix4d& vec) const 
{
    GenCurve res;
    for (const auto vertex : *this)
        res.push_back(vertex * vec);
    return res;
}

GenCurve& GenCurve::operator*=(const Matrix4d& vec) 
{
    *this = this->operator*(vec);
    return *this;
}

MeshObject::MeshObject(const GenCurve& gencurve, const Color& color, size_t rotate_cnt)
{
    double angle = 360. / rotate_cnt;
    Matrix4d rot_mtx(cos(qDegreesToRadians(angle)), 0, sin(qDegreesToRadians(angle)), 0,
                     0, 1, 0, 0,
                     -sin(qDegreesToRadians(angle)), 0, cos(qDegreesToRadians(angle)), 0,
                     0, 0, 0, 1);
    GenCurve curve(gencurve);
    size_t steps_cnt = curve.size();
    PolyIds top_base, bottom_base;
    for (size_t i = 0; i < rotate_cnt; i++)
    {
        for (size_t j = 0; j < steps_cnt - 1; j++)
        {
            m_mesh.add_vertex(curve[j]);
            PolyIds new_polygon = { i * steps_cnt + j, i * steps_cnt + j + 1,
                ((i + 1) * steps_cnt + j + 1) % (steps_cnt * rotate_cnt), ((i + 1) * steps_cnt + j) % (steps_cnt * rotate_cnt)};
            new_polygon.setColor(color);
            // m_mesh.add_polygon(new_polygon);
            addPoly(new_polygon);
        }
        m_mesh.add_vertex(curve[steps_cnt - 1]);
        top_base.push_back(i * steps_cnt);
        bottom_base.push_back((i + 1) * steps_cnt - 1);
        curve *= rot_mtx;
    }
    top_base.setColor(color);
    bottom_base.setColor(color);
    //std::reverse(std::begin(top_base), std::end(top_base));
    std::reverse(std::begin(bottom_base), std::end(bottom_base));
    
    addPoly(top_base);
    addPoly(bottom_base);
    updateCenter();
    // m_mesh.add_polygon(top_base);
    // m_mesh.add_polygon(bottom_base);
}

Point3D MeshObject::getCenter() const
{
    return m_center;
}

void MeshObject::transform(const Matrix4d &mx, const Point3D &center)
{
    m_mesh = (m_mesh - center) * mx + center;
}

void MeshObject::updateCenter()
{
    m_center = Point3D(0, 0, 0);

    for (const auto &vertex : m_mesh.get_vertices())
        m_center += vertex;
    
    m_center = Vector3d(m_center.x() / m_mesh.n_vertices(),
        m_center.y() / m_mesh.n_vertices(),
        m_center.z() / m_mesh.n_vertices());
}

Bbox3d MeshObject::bbox() const
{
    return m_mesh.bbox();
}

std::shared_ptr<BaseObject> MeshObject::clone() const
{
    return std::shared_ptr<MeshObject>(new MeshObject(*this));
}

std::vector<Vertex> MeshObject::getVertices() const
{
    return m_mesh.get_vertices();
}

std::vector<Edge> MeshObject::getEdges() const
{
    std::vector<Edge> result;
    /*for (const auto &poly : m_polygons)
        for (size_t i = 0; i < poly.size() - 1; i++)
            result.emplace_back(poly[i], poly[i + 1]);*/
    return result;
}

Mesh MeshObject::getMesh() const
{
    return m_mesh;
}

void MeshObject::setMesh(const Mesh &mesh)
{
    m_mesh = mesh;
    updateCenter();
}

bool MeshObject::addPoly(const PolyIds &poly)
{
    if (poly.size() < 3)
        return false;
    
    if (poly.size() == 3)
        m_mesh.add_polygon(poly);
    else
    {
        for (size_t i = 1; i < poly.size() - 1; i++)
        {
            PolyIds tmp = { poly[0], poly[i], poly[i + 1] };
            tmp.setColor(poly.getColor());
            m_mesh.add_polygon(tmp);
        }
    }
    return true;
}

bool MeshObject::addVertex(const Vertex &vertex)
{
    m_mesh.add_vertex(vertex);
    return true;
}
