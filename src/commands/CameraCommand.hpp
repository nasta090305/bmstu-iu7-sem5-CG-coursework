#pragma once

#include "commands/command.hpp"
#include "types.hpp"

class CameraCommand : public BaseCommand
{
public:
    CameraCommand(const std::shared_ptr<Scene> &scene, int camera_id) : BaseCommand(scene), m_cameraId(camera_id) {};
    virtual int getResult() override { return m_cameraId; };
protected:
    int m_cameraId = -1;
};

class CameraNewCommand : public CameraCommand
{
public:
    CameraNewCommand() = delete;
    CameraNewCommand(const std::shared_ptr<Scene> &scene) : CameraCommand(scene, 0) {}
    virtual bool execute() override;
};

class CameraDeleteCommand : public CameraCommand
{
public:
    CameraDeleteCommand() = delete;
    CameraDeleteCommand(const std::shared_ptr<Scene> &scene, int id) : CameraCommand(scene, id) {}
    
    virtual bool execute() override;
};

class CameraSetActiveCommand : public CameraCommand
{
public:
    CameraSetActiveCommand() = delete;
    CameraSetActiveCommand(const std::shared_ptr<Scene> &scene, int id) : CameraCommand(scene, id) {}
    virtual bool execute() override;
};

class CameraMoveCommand : public CameraCommand
{
public:
    CameraMoveCommand() = delete;
    CameraMoveCommand(const std::shared_ptr<Scene> &scene, int id, const Vector3d &offset) : CameraCommand(scene, id), m_offset(offset) {}
    virtual bool execute() override;
private:
    Vector3d m_offset{};
};

class CameraRotateCommand : public CameraCommand
{
public:
    CameraRotateCommand() = delete;
    CameraRotateCommand(const std::shared_ptr<Scene> &scene, int id, const Vector3d &offset) : CameraCommand(scene, id), m_offset(offset) {}
    virtual bool execute() override;
private:
    Vector3d m_offset;
};
