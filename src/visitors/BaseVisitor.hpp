#pragma once
class Scene;
class ObjectComposite;
class MeshObject;
class MeshLight;
class ICamera;

class BaseVisitor
{
public:
    BaseVisitor() = default;

    virtual void visit(const Scene &scene) = 0;
    virtual void visit(const ObjectComposite &composite) = 0;
    virtual void visit(const MeshObject &model) = 0;
    virtual void visit(const MeshLight &model) = 0;
    virtual void visit(const ICamera &camera) = 0;
};

class Visitable
{
public:
    virtual void accept(BaseVisitor &visitor) = 0;
};
