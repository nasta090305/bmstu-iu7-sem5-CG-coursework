#pragma once
#include <memory>
#include <any>
#include "objects/MeshObject/MeshObject.hpp"

class BaseObjectBuilder
{
public:
    BaseObjectBuilder() = default;
    ~BaseObjectBuilder() = default;
    
    virtual bool build(std::any&&) = 0;
    virtual std::shared_ptr<BaseObject> get() const = 0;
};

using BuilderDispatcher = BaseDispatcher<BaseObjectBuilder>;
template<typename Derived, typename Object>
using CBuilder = IMetaFactory<BaseObjectBuilder, Derived, Object::_compile_time_id>;
