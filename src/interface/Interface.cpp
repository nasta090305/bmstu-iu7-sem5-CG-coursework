//
// Created by abige on 28/05/2024.
//

#include "Interface.hpp"
#include "commands/CameraCommand.hpp"
#include "commands/ObjectCommand.hpp"
#include "commands/HistoryCommand.hpp"
#include "exceptions.hpp"

#include <memory>
#include <iostream>
#include <sstream>

#include <QDebug>

void Interface::draw()
{
    if (!m_app->getActiveScene())
        return;
    m_app->getActiveScene()->m_scene->draw();
}

int Interface::loadScene(const std::string &path)
{
    int scene_id = m_app->loadScene(path);

    return scene_id;
}

int Interface::setScene(int objectId)
{
    m_app->setActiveScene(objectId);
    return 0;
}

void Interface::deleteScene(int objectId)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<ObjectDeleteCommand>(m_app->getActiveScene()->m_scene, objectId);
    facade.execute(command);
}

int Interface::loadObject(const std::string &path)
{
    if (!m_app->getActiveScene())
        return 0;
    auto command = std::make_shared<ObjectLoadCommand>(m_app->getActiveScene()->m_scene, path);
    facade.execute(command);

    return command->getResult();
}

void Interface::deleteObject(int objectId)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<ObjectDeleteCommand>(m_app->getActiveScene()->m_scene, objectId);
    facade.execute(command);
}

void Interface::deleteAllObject()
{
    if (!m_app->getActiveScene())
        return;
    for (const auto &object : m_app->getActiveScene()->m_scene->getObjects())
    {
        // saveState(id);
        auto command = std::make_shared<ObjectDeleteCommand>(m_app->getActiveScene()->m_scene, object->getId());
        facade.execute(command);
    }
}

void Interface::moveObject(int objectId, const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    // saveState(objectId);
    auto command = std::make_shared<ObjectMoveCommand>(m_app->getActiveScene()->m_scene, objectId, param);
    facade.execute(command);
    draw();
}

void Interface::rotateObject(int objectId, const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    // saveState(objectId);
    auto command = std::make_shared<ObjectRotateCommand>(m_app->getActiveScene()->m_scene, objectId, param);
    facade.execute(command);
    draw();
}

void Interface::scaleObject(int objectId, const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    //saveState(objectId);
    auto command = std::make_shared<ObjectScaleCommand>(m_app->getActiveScene()->m_scene, objectId, param);
    facade.execute(command);
    draw();
}

void Interface::moveAllObject(const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    for (const auto &object : m_app->getActiveScene()->m_scene->getObjects())
    {
        // saveState(id);
        auto command = std::make_shared<ObjectMoveCommand>(m_app->getActiveScene()->m_scene, object->getId(), param);
        facade.execute(command);
    }
    draw();
}

void Interface::rotateAllObject(const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    for (const auto &object : m_app->getActiveScene()->m_scene->getObjects())
    {
        // saveState(id);
        auto command = std::make_shared<ObjectRotateCommand>(m_app->getActiveScene()->m_scene, object->getId(), param);
        facade.execute(command);
    }
    draw();
}

void Interface::scaleAllObject(const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    for (const auto &object : m_app->getActiveScene()->m_scene->getObjects())
    {
        // saveState(id);
        auto command = std::make_shared<ObjectScaleCommand>(m_app->getActiveScene()->m_scene, object->getId(), param);
        facade.execute(command);
    }
    draw();
}


//bool Interface::hasObjectId(int objectId)
//{
//    if (!m_app->getActiveScene())
//        return;
//    return meta->getObjects().find(objectId) != meta->getObjects().end();
//}
//
//bool Interface::hasCameraId(int cameraId)
//{
//    if (!m_app->getActiveScene())
//        return;
//    return meta->getCameras().find(cameraId) != meta->getCameras().end();
//}

int Interface::newCamera()
{
    if (!m_app->getActiveScene())
        return 0;
    auto command = std::make_shared<CameraNewCommand>(m_app->getActiveScene()->m_scene);
    facade.execute(command);

    int cameraId = command->getResult();
    setActiveCamera(cameraId);

    return cameraId;
}

void Interface::deleteCamera(int cameraId)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<CameraDeleteCommand>(m_app->getActiveScene()->m_scene, cameraId);
    facade.execute(command);
    draw();
}

void Interface::setActiveCamera(int cameraId)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<CameraSetActiveCommand>(m_app->getActiveScene()->m_scene, cameraId);
    facade.execute(command);
    draw();
}

void Interface::moveCamera(int cameraId, const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<CameraMoveCommand>(m_app->getActiveScene()->m_scene, cameraId, -param);
    facade.execute(command);
    draw();
}

void Interface::rotateCamera(int cameraId, const Vector3d &param)
{
    if (!m_app->getActiveScene())
        return;
    auto command = std::make_shared<CameraRotateCommand>(m_app->getActiveScene()->m_scene, cameraId, -param);
    facade.execute(command);
    draw();
}

//void Interface::saveState(int objectId)
//{
//    if (objectId < 0) {
//        throw BaseException("No objects");
//        return;
//    }
//    auto command = std::make_shared<SaveStateCommand>(m_app->getActiveScene()->m_scene, objectId);
//    facade.execute(command);
//}
//
//void Interface::restoreState(int objectId)
//{
//    auto command = std::make_shared<RestoreStateCommand>(m_app->getActiveScene()->m_scene, objectId);
//
//    facade.execute(command);
//
//    draw();
//}
