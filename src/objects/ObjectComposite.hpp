#pragma once
#include "objects/BaseObject.hpp"
#include "visitors/BaseVisitor.hpp"

class ObjectComposite : public BaseObject
{
public:
    ObjectComposite() = default;
    explicit ObjectComposite(std::shared_ptr<BaseObject> &object);
    explicit ObjectComposite(const std::vector<std::shared_ptr<BaseObject>> &objects);

    void accept(BaseVisitor& v) override;

    int add(const std::shared_ptr<BaseObject> &object) override;
    bool remove(int objectId) override;
    void updateCenter() override;

    virtual Vector3d getCenter();
    void transform(const Matrix4d &mx, const Vector3d &center) override;

    std::shared_ptr<BaseObject> getObject(int id) const override;

private:
    std::vector<std::shared_ptr<BaseObject>> m_elements;
};
