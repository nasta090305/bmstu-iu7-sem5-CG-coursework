#pragma once

#include <map>
#include <memory>

#include "types.hpp"
#include "static_notations.hpp"
#include "visitors/BaseVisitor.hpp"
#include "Transform.hpp"
#include "history/Snapshot.hpp"

using BaseObjectPtr = std::shared_ptr<class BaseObject>;
using BaseObjectWPtr = std::weak_ptr<class BaseObject>;
class BaseObject
{
public:
    BaseObject() {};
    virtual ~BaseObject() = default;

    virtual void accept(BaseVisitor& v) {};

    virtual int add(const BaseObjectPtr &) { return false; }
    virtual bool remove(int objectId) { return false; }
    
    virtual Point3D getCenter() const = 0;
    virtual void updateCenter() = 0;
    virtual Bbox3d bbox() const = 0;

    virtual BaseObjectPtr getObject(int objectId) const {return nullptr; };

    virtual std::unique_ptr<Snapshot> createMemento() {return std::make_unique<Snapshot>(m_transformation);};
    virtual void restoreState(std::shared_ptr<Snapshot> snapshot) 
    {
        if (snapshot != nullptr) 
            m_transformation = snapshot->getData();
    };

    virtual void transform(const Matrix4d &mx, const Point3D &center) = 0;
    virtual Matrix4d& getTransformMatrix() { return m_transformation; };
    virtual Matrix4d getTransformMatrix() const { return m_transformation; };
    virtual BaseObjectPtr clone() const = 0;
protected:
    Matrix4d m_transformation{};
    size_t m_id{};
    Point3D m_center{};
};

using ObjectDispatcher = BaseDispatcher<BaseObject>;
template<typename Derived, int id>
using CObject = IMetaFactory<BaseObject, Derived, id>;
