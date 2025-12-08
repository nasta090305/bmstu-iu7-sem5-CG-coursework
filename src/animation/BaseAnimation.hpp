#pragma once
#include "static_notations.hpp"
#include "objects/BaseObject.hpp"
#include "types.hpp"


using BaseAnimationPtr = std::shared_ptr<class BaseAnimation>;
class BaseAnimation 
{
public:
    BaseAnimation() = default;
    virtual ~BaseAnimation() = default;

    virtual bool animate(BaseObjectPtr) const = 0;
    virtual bool update() = 0;
};

using AnimationDispatcher = BaseDispatcher<BaseAnimation>;
template<typename Derived, int id>
using CAnimation = IMetaFactory<BaseAnimation, Derived, id>;
