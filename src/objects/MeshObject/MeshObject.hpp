#pragma once
#include "objects/BaseObject.hpp"
#include "types.hpp"
#include "objects_ids.hpp"

class GenCurve : public std::vector<Vertex>
{
    using Base = std::vector<Vertex>;
public:
    using Base::Base;
    //GenCurve(const std::string& equation, size_t steps_cnt = 50);
    //GenCurve(std::vector<Vertex>& points, size_t steps_cnt = 50);
    //GenCurve(std::vector<Vertex>& points);

    GenCurve operator*(const Matrix4d& vec) const;
    GenCurve& operator*=(const Matrix4d& vec);
};

class MeshObject 
    : public CObject<MeshObject, eObjectIds::mesh_object>
{
    friend class DrawVisitor;
public:
    MeshObject() = default;
    MeshObject(const MeshObject&) = default;
    MeshObject(MeshObject&&) = default;
    MeshObject(const Mesh &mesh) : m_mesh(mesh) { updateCenter(); }
    MeshObject(Mesh &&mesh) : m_mesh(std::move(mesh)) { updateCenter(); }
    MeshObject(const GenCurve& gencurve, const Color& color, size_t rotate_cnt = 36);
    
    // BaseObject
    virtual Point3D getCenter() const override;
    virtual void transform(const Matrix4d &mx, const Point3D &center) override;
    virtual void updateCenter() override;
    virtual Bbox3d bbox() const override;
    virtual std::shared_ptr<BaseObject> clone() const override;

    virtual std::vector<Vertex> getVertices() const;
    virtual std::vector<Edge> getEdges() const;
    virtual Mesh getMesh() const;
    virtual Mesh &getMesh() { return m_mesh; };
    virtual void setMesh(const Mesh&);
    virtual bool addPoly(const PolyIds &);
    virtual bool addVertex(const Vertex &);

    virtual void accept(BaseVisitor &v) override { v.visit(*this); };
protected:
    Mesh m_mesh;
};
