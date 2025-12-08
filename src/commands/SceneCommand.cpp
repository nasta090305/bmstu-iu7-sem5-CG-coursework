//#include "SceneCommand.hpp"
//
//bool SceneRenderCommand::_execute() const
//{
//    auto manager = ManagerSolution::getDrawManager();
//    manager->drawScene();
//    return true;
//}
//
//bool SceneLoadCommand::_execute()
//{
//    auto manager = ManagerSolution::getLoadManager();
//    m_objectId = manager->loadScene(m_path);
//    // m_objectId = manager->loadMeshModel(m_path);
//    return true;
//}
//
//bool SceneDeleteCommand::_execute() const
//{
//    auto manager = ManagerSolution::getSceneManager();
//    return true;
//}
//
