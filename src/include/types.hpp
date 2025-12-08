#pragma once
#undef min
#undef max
#include <QtCore/QtCore>
#include <QMatrix4x4>
#include <ranges>

using Vector3d = QVector3D;
using Vector4d = QVector4D;
using Matrix4d = QMatrix4x4;

// !!! TOTAL FIXME !!!

using Edge = std::pair<Vector3d, Vector3d>;
using Vertex = Vector3d;
using Point3D = Vector3d;

// TODO: using small_vector = std::vector<_Ty, short_allocator>;
template<typename _Ty, size_t _Size = 4>
class small_vector
{
    using _Mybase = ::std::array<_Ty, _Size>;

    using value_type = _Mybase::value_type;
    using size_type = _Mybase::size_type;
    using difference_type = _Mybase::difference_type;
    using pointer = _Mybase::pointer;
    using const_pointer = _Mybase::const_pointer;
    using reference = _Mybase::reference;
    using const_reference = _Mybase::const_reference;

    using iterator = _Mybase::iterator;
    using const_iterator = _Mybase::const_iterator;
public:

    void push_back(const _Ty &val) {
        m_data[m_size++] = val;
    }

    void push_back(_Ty &&val) {
        m_data[m_size++] = std::move(val);
    }

    [[nodiscard]] size_type size() const noexcept {
        return m_size;
    }

    [[nodiscard]] bool empty() const noexcept {
        return m_size == 0;
    }

    reference operator[](size_type pos) noexcept {
        return m_data[pos];
    }

    [[nodiscard]] constexpr const_reference operator[](size_type pos) const noexcept {
        return m_data[pos];
    }

    [[nodiscard]] constexpr iterator begin() noexcept {
        return iterator(m_data.data(), 0);
    }

    [[nodiscard]] constexpr const_iterator begin() const noexcept {
        return const_iterator(m_data.data(), 0);
    }

    [[nodiscard]] constexpr iterator end() noexcept {
        return iterator(m_data.data(), m_size);
    }

    [[nodiscard]] constexpr const_iterator end() const noexcept {
        return const_iterator(m_data.data(), m_size);
    }
private:
    _Mybase m_data;
    size_type m_size{ 0 };
};

struct Color
{
    uint8_t r, g, b;
    Color() = default;
    Color(uint8_t r, uint8_t g, uint8_t b) : r(std::clamp(r, uint8_t(0), uint8_t(255))), g(std::clamp(g, uint8_t(0), uint8_t(255))), b(std::clamp(b, uint8_t(0), uint8_t(255))) {};
    Color operator*(float I) const { return Color(uint8_t(r * I), uint8_t(g * I), uint8_t(b * I)); };
};

struct Bbox2d
{
    float xmin{}, xmax{};
    float ymin{}, ymax{};
    Point3D center{};
    Bbox2d() = default;
    Bbox2d(const Bbox2d&) = default;
    Bbox2d(Bbox2d&&) = default;
    Bbox2d(float xmin, float ymin, float xmax, float ymax) : xmin(xmin), ymin(ymin), xmax(xmax), ymax(ymax)
    {
        center = Point3D((xmin + xmax) / 2, (ymin + ymax) / 2, 0);
    }
    Bbox2d(const Point3D &pmin, const Point3D &pmax)
    {
        xmin = pmin.x();
        ymin = pmin.y();
        xmax = pmax.x();
        ymax = pmax.y();
        center = Point3D((xmin + xmax) / 2, (ymin + ymax) / 2, (pmin.z() + pmax.z()) / 2);
    }
};

struct Bbox3d
{
    float xmin{}, xmax{};
    float ymin{}, ymax{};
    float zmin{}, zmax{};
    Point3D center{};
    Bbox3d() = default;
    // Bbox3d(const Bbox3d &) = default;
    // Bbox3d(Bbox3d &&) = default;
    Bbox3d(float xmin, float ymin, float zmin, float xmax, float ymax, float zmax) : xmin(xmin), ymin(ymin), zmin(zmin), xmax(xmax), ymax(ymax), zmax(zmax)
    {
        center = Point3D((xmin + xmax) / 2.0f, (ymin + ymax) / 2.0f, (zmin + zmax) / 2.0f);
    }
    Bbox3d(const Point3D &pmin, const Point3D &pmax)
    {
        xmin = pmin.x();
        ymin = pmin.y();
        xmax = pmax.x();
        ymax = pmax.y();
        center = Point3D((xmin + xmax) / 2.0f, (ymin + ymax) / 2.0f, (pmin.z() + pmax.z()) / 2.0f);
    }
};

class Poly : public std::vector<Vertex>
{
	using Base = std::vector<Vertex>;
public:
    using Base::Base;

    Bbox3d bbox() const;
    Vector3d normal() const;
    small_vector<Point3D> get_intersections(int y) const;
    void for_each_pixel(const std::function<void(int, int, float)> &f) const;

    std::optional<QVector3D> intersect(const QVector3D &rayOrigin, const QVector3D &rayDirection) const
    {
        if (this->size() == 3) {
            return intersect_triangle(rayOrigin, rayDirection, (*this)[0], (*this)[1], (*this)[2]);
        }

        if (this->size() == 4) {
            auto intersection1 = intersect_triangle(rayOrigin, rayDirection, (*this)[0], (*this)[1], (*this)[2]);
            if (intersection1.has_value())
                return intersection1;

            return intersect_triangle(rayOrigin, rayDirection, (*this)[0], (*this)[2], (*this)[3]);

        }

        return std::nullopt;

    }

    static std::optional<QVector3D> intersect_triangle(const QVector3D &rayOrigin, const QVector3D &rayDirection,
        const QVector3D &v0, const QVector3D &v1, const QVector3D &v2) {
        const float EPSILON = 1e-6;

        QVector3D edge1 = v1 - v0;
        QVector3D edge2 = v2 - v0;

        QVector3D h = QVector3D::crossProduct(rayDirection, edge2);
        float det = QVector3D::dotProduct(edge1, h);

        if (std::fabs(det) < EPSILON) {
            return std::nullopt;
        }

        float invDet = 1.0f / det;

        QVector3D s = rayOrigin - v0;
        float u = QVector3D::dotProduct(s, h) * invDet;
        if (u < 0.0f || u > 1.0f) {
            return std::nullopt;
        }

        QVector3D q = QVector3D::crossProduct(s, edge1);
        float v = QVector3D::dotProduct(rayDirection, q) * invDet;
        if (v < 0.0f || u + v > 1.0f) {
            return std::nullopt;
        }

        float t = QVector3D::dotProduct(edge2, q) * invDet;
        if (t > EPSILON) {
            return rayOrigin + rayDirection * t;
        }

        return std::nullopt;
    }

    Poly operator*(const Matrix4d &vec) const;
    Poly &operator*=(const Matrix4d &vec);

    Poly operator+(const Vector3d &vec) const;
    Poly &operator+=(const Vector3d &vec);

    Poly operator-(const Vector3d &vec) const;
    Poly &operator-=(const Vector3d &vec);

    void setColor(const Color &color);
    Color getColor() const;
public:
    Color m_color{};
    float m_opacity{};
    float m_reflection_coeff{};
};

class PolyIds : public std::vector<size_t>
{
    using _MyBase = std::vector<size_t>;
public:
    using _MyBase::_MyBase;
    PolyIds(_MyBase &&vector) : _MyBase(std::move(vector)) {}

    void setColor(const Color &color) { m_color = color; }
    Color getColor() const { return m_color; }
public:
    Color m_color{};
    float m_opacity{};
    float m_reflection_coeff{};
};

class Mesh
{
    using vbase = Poly;
    using pbase = std::vector<PolyIds>;

    class MeshIterator
    {
        using Type = MeshIterator;
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = Mesh::vbase;
        using difference_type = ptrdiff_t;
        using pointer = value_type *;
        using reference = value_type &;

        ~MeshIterator() = default;
        MeshIterator() = default;

        MeshIterator(const Type &other);
        MeshIterator(const Mesh &mesh);

        const value_type operator*() const;

        const Type &operator[](int j) const;
        operator bool() const;

        auto operator<=>(const Type &other) const { return m_id <=> other.m_id; }

        Type &operator++();
        Type operator++(int);
        Type &operator--();
        Type operator--(int);
        Type &operator+=(int j);
        Type &operator-=(int j);

        Type operator+(size_t x) const;
        Type operator-(size_t x) const;
        difference_type operator-(Type j) const;
    private:
        std::shared_ptr<Mesh::vbase> m_vertices;
        std::shared_ptr<Mesh::pbase> m_polygons;
        size_t m_id{};
    };
public:
    using value_type = vbase;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using reference = const value_type&;
    using iterator = MeshIterator;
    using const_iterator = MeshIterator;

    ~Mesh() = default;
    Mesh();
    //Mesh(const Mesh&) = default;
    //Mesh(Mesh&&) = default;
    Mesh(const vbase &vertices, const pbase &polys);

    void add_vertex(const Vertex &vertex);
    //void add_vertex(auto &&vertices);
    vbase get_vertices() const;

    void add_polygon(const PolyIds &poly);
    PolyIds get_polygon(size_t i) const;
    void set_polygon(size_t i, const PolyIds &poly);
    pbase get_polygons() const;

    size_t size() const;
    size_t n_vertices() const;
    Bbox3d bbox() const;

    Mesh operator*(const Matrix4d &vec) const;
    Mesh &operator*=(const Matrix4d &vec);

    Mesh operator+(const Vector3d &vec) const;
    Mesh &operator+=(const Vector3d &vec);

    Mesh operator-(const Vector3d &vec) const;
    Mesh &operator-=(const Vector3d &vec);

    MeshIterator begin() const;
    MeshIterator end() const;
protected:
    void updateBbox(const Vertex &);
protected:
    std::shared_ptr<vbase> m_vertices;
    std::shared_ptr<pbase> m_polygons;
    Bbox3d m_bbox{};
};
