#pragma once
#include "objects/MeshObject/MeshObject.hpp"
#include "load/builders/BaseObjectBuilder.hpp"

#include <memory>

class BaseObjectLoader
{
public:
    virtual ~BaseObjectLoader() = default;

    virtual BaseObjectPtr load() = 0;
};

using LoaderDispatcher = BaseDispatcher<BaseObjectLoader>;
template<typename Derived, typename Object>
using CLoader = IMetaFactory<BaseObjectLoader, Derived, Object::_compile_time_id>;
