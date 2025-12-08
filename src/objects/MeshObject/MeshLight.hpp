#pragma once
#include "MeshObject.hpp"
#include "objects/light_source/BaseLightSource.hpp"

class MeshLight
    : public IMetaFactory<MeshObject, MeshLight, eObjectIds::mesh_light>
    , virtual public ISource
{
    friend class DrawVisitor;
public:
    MeshLight() = default;
    MeshLight(const MeshLight&) = default;
    MeshLight(MeshLight &&) = default;
    MeshLight(const Mesh &mesh) : MeshObject(mesh) { updateCenter(); }
    MeshLight(Mesh &&mesh) : MeshObject(std::move(mesh)) { updateCenter(); }
    ~MeshLight() override = default;
    
    virtual std::shared_ptr<BaseObject> clone() const override;

    virtual Vector3d getColor() const override;
    virtual double getIntensity() const override;

    virtual void accept(BaseVisitor &v) override { v.visit(*this); };
};
