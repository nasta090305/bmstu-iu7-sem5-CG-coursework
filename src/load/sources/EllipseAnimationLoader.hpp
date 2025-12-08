#pragma once
#include "BaseAnimationLoader.hpp"
#include "animation/EllipseAnimation.hpp"

#include <yaml-cpp/yaml.h>

class EllipseAnimationLoader 
    : public CAnimationLoader<EllipseAnimationLoader, EllipseAnimation>
{
public:
    ~EllipseAnimationLoader() = default;

    // FIXME !!!!!
    BaseAnimationPtr load(const YAML::Node &node)
    {   
        if (!node)
            return nullptr;
        auto animation = std::make_shared<EllipseAnimation>();
        animation->setAngleX(node["angle_x"].as<float>());
        animation->setAngleY(node["angle_y"].as<float>());
        animation->setRa(node["r_a"].as<float>());
        animation->setRb(node["r_b"].as<float>());
        animation->setSpeed(node["speed"].as<float>());
        const auto coords = node["center"].as<std::vector<float>>();
        animation->setCenter(Point3D(coords[0], coords[1], coords[2]));
        
        return animation;
    }
};
