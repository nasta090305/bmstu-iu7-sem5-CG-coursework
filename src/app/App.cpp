#include "App.hpp"
#include "load/sources/SceneCreator.hpp"

void App::accept(BaseVisitor &v) 
{

}

App::scene_collection App::getScenes() const
{
    return m_scenes;
}

App::value_type App::getScene(size_t objectId) const
{
    for (const auto &scene : m_scenes)
        if (scene->getId() == objectId)
            return scene;
    return nullptr;
}

bool App::setActiveScene(size_t id)
{
    m_activeScene = id;
    return false;
}

App::value_type App::getActiveScene() const
{
    if (m_scenes.size())
        return m_scenes[m_activeScene];
    return nullptr;
}

bool App::removeScene(const size_t id) {
    for (auto iter = m_scenes.begin(); iter < m_scenes.end(); iter++)
        if ((*iter)->getId() == id) {
            m_scenes.erase(iter);
            return true;
        }
    return false;
}

size_t App::addScene(const std::shared_ptr<Scene> &obj)
{
    auto scene = std::make_shared<SceneMeta>(obj);
    scene->setId(m_scenes.size());
    m_scenes.push_back(scene);
    if (m_activeScene == 0)
        setActiveScene(scene->getId());
    return scene->getId();
}

int App::loadScene(const std::string_view &path)
{
    // FIXME
    SceneCreator sc(path, std::make_shared<SceneBuilder>());
    auto scene = sc.load();
    return addScene(scene);
}

App::iterator App::begin() 
{
    return m_scenes.begin();
}

App::const_iterator App::begin() const 
{
    return m_scenes.begin();
}

App::iterator App::end() 
{
    return m_scenes.end();
}

App::const_iterator App::end() const 
{
    return m_scenes.end();
}
