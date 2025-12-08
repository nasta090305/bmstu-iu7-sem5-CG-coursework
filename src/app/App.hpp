#pragma once
#include <memory>

#include "objects/BaseObject.hpp"
#include "scene/Scene.hpp"
#include "animation/BaseAnimation.hpp"

class App
{
    struct SceneMeta
    {
        explicit SceneMeta(const std::shared_ptr<Scene> &scene) : m_scene(scene) {}

        size_t m_id{};
        std::shared_ptr<Scene> m_scene;

        size_t getId() const { return m_id; }
        void setId(size_t id) { m_id = id; }
    };
public:
    using value_type = std::shared_ptr<SceneMeta>;
    using reference = std::shared_ptr<value_type> &;
    using const_reference = const std::shared_ptr<value_type> &;

    using scene_collection = std::vector<value_type>;
    using iterator = scene_collection::iterator;
    using const_iterator = scene_collection::const_iterator;
public:
    App() {};
    ~App() = default;

    size_t addScene(const std::shared_ptr<Scene> &obj);
    value_type getScene(size_t id) const;
    bool setActiveScene(size_t id);
    value_type getActiveScene() const;
    bool removeScene(size_t);
    int loadScene(const std::string_view &path);

    scene_collection getScenes() const;
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;

    void accept(BaseVisitor& v);

private:
    size_t m_activeScene = 0;
    scene_collection m_scenes;
};
