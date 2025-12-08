#pragma once
#include "../MeshObject/MeshObject.hpp"

class GenCurve : public std::vector<Vertex>
{
    using Base = std::vector<Vertex>;
public:
    using Base::Base;
    GenCurve(const std::string& equation, size_t steps_cnt=50);
    GenCurve(std::vector<Vertex>& points, size_t steps_cnt=50);
};

class MeshRevolution
    : public IMetaFactory<MeshObject, MeshRevolution, eObjectIds::mesh_revolution>
{
    friend class DrawVisitor;
public:
    MeshRevolution() = default;
    MeshRevolution(const MeshRevolution&) = default;
    MeshRevolution(MeshRevolution&&) = default;
    MeshRevolution(const GenCurve& gencurve);
    ~MeshRevolution() override = default;

    virtual void accept(BaseVisitor& v) override { v.visit(*this); };
};