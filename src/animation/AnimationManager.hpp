#pragma once
#include "BaseAnimation.hpp"
#include "scene/Scene.hpp"

using AnimationManagerPtr = std::shared_ptr<class AnimationManager>;
class AnimationManager
{
public:
    AnimationManager(const std::shared_ptr<Scene> &scene) : m_scene(scene) {};
    void animate(int obj_id)
    {
        auto obj_meta = m_scene->getObject(obj_id);
        if (!obj_meta->m_animation)
            return;
        obj_meta->m_animation->animate(obj_meta->m_object);
    }
    void animateAll()
    {
        for (const auto &obj : *m_scene)
            animate(obj->getId());
        m_scene->draw();
    }
    void stop() 
    {
    }
    void setAnimationSpeed(float speed)
    {
    }
protected:
    std::shared_ptr<Scene> m_scene;
};
