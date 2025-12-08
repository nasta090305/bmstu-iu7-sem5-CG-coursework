#pragma once
#include <memory>

#include "scene/Scene.hpp"

class SceneBuilder
{
public:
    SceneBuilder() = default;
    ~SceneBuilder() = default;

    std::shared_ptr<Scene> get() const { return m_scene; };
    bool buildObject(const std::shared_ptr<Scene::ObjectMeta> &object) { m_scene->addObject(object); };
protected:
    std::shared_ptr<Scene> m_scene{};
};
