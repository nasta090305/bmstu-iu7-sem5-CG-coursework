#pragma once
#include <memory>

#include "load/builders/BaseObjectBuilder.hpp"
#include "objects/MeshObject/MeshLight.hpp"

class MeshLightBuilder 
    : public CBuilder<MeshLightBuilder, MeshLight>
{
public:
    MeshLightBuilder() = default;
    ~MeshLightBuilder() = default;

    virtual bool build(std::any&& poly) override
    {
        if (!m_meshObject)
            m_meshObject = std::make_shared<MeshLight>();
        if (poly.type() == typeid(PolyIds))
            return m_meshObject->addPoly(std::any_cast<PolyIds>(std::move(poly)));
        else if (poly.type() == typeid(Vertex))
            return m_meshObject->addVertex(std::any_cast<Vertex>(std::move(poly)));
        else
            throw std::exception("Unknown type");
        return false;
    }
    virtual std::shared_ptr<BaseObject> get() const { return m_meshObject; }
protected:
    std::shared_ptr<MeshLight> m_meshObject{};
};
