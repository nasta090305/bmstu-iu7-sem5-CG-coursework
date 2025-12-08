#include "CameraCommand.hpp"
#include "managers/ManagerSolution.hpp"
#include "objects/camera/CameraFactory.hpp"

bool CameraNewCommand::execute()
{
    auto camera = CameraFactory::create(CameraType::FPV_CAM);
    Scene::ObjectMeta::ObjectProps props("Camera", true, Transformation::getResultMatrix(camera->getCenter(), { 1, 1, 1 }, { 0, 0, 0 }));
    m_cameraId = m_scene->addObject(std::make_shared<Scene::ObjectMeta>(props, camera, nullptr));
    return true;
}

bool CameraDeleteCommand::execute()
{
    m_scene->removeObject(m_cameraId);
    return true;
}

bool CameraSetActiveCommand::execute()
{
    m_scene->setActiveCamera(m_cameraId);
    return true;
}

bool CameraMoveCommand::execute()
{
    m_scene->moveObject(m_cameraId, m_offset);
    return true;
}

bool CameraRotateCommand::execute()
{
    m_scene->rotateObject(m_cameraId, m_offset);
    return true;
}
