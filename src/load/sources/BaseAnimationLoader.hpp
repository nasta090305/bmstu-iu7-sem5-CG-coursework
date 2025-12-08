#pragma once
#include "static_notations.hpp"
#include "animation/BaseAnimation.hpp"

#include <yaml-cpp/yaml.h>

class BaseAnimationLoader
{
public:
    virtual ~BaseAnimationLoader() = default;

    virtual BaseAnimationPtr load(const YAML::Node &node) = 0;
private:
    YAML::Node m_node;
};

using AnimationLoaderDispatcher = BaseDispatcher<BaseAnimationLoader>;
template<typename Derived, typename Object>
using CAnimationLoader = IMetaFactory<BaseAnimationLoader, Derived, Object::_compile_time_id>;

#include "EllipseAnimationLoader.hpp"
