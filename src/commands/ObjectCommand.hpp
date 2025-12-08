#pragma once

#include "commands/command.hpp"
#include "types.hpp"

class ObjectCommand : public BaseCommand
{
public:
    ObjectCommand(const std::shared_ptr<Scene> &scene, int object_id) : BaseCommand(scene), m_objectId(object_id) {};
    virtual int getResult() override { return m_objectId; };
protected:
    int m_objectId = -1;
};


class ObjectDeleteCommand : public ObjectCommand
{
public:
    ObjectDeleteCommand() = delete;
    ObjectDeleteCommand(const std::shared_ptr<Scene> &scene, int id) : ObjectCommand(scene, id) {}
    virtual bool execute() override;
};

class ObjectMoveCommand : public ObjectCommand
{
public:
    ObjectMoveCommand() = delete;
    ObjectMoveCommand(const std::shared_ptr<Scene> &scene, int id, const Vector3d &offset) : ObjectCommand(scene, id), m_offset(offset) {}
    virtual bool execute() override;
private:
    Vector3d m_offset{};
};

class ObjectRotateCommand : public ObjectCommand
{
public:
    ObjectRotateCommand() = delete;
    ObjectRotateCommand(const std::shared_ptr<Scene> &scene, int id, const Vector3d &rotation) : ObjectCommand(scene, id), m_rotation(rotation) {}
    virtual bool execute() override;
private:
    Vector3d m_rotation{};
};

class ObjectScaleCommand : public ObjectCommand
{
public:
    ObjectScaleCommand() = delete;
    ObjectScaleCommand(const std::shared_ptr<Scene> &scene, int id, const Vector3d &scale) : ObjectCommand(scene, id), m_scale(scale) {}
    virtual bool execute() override;
private:
    Vector3d m_scale{};
};

class ObjectLoadCommand : public ObjectCommand
{
public:
    ObjectLoadCommand() = delete;
    ObjectLoadCommand(const std::shared_ptr<Scene> &scene, const std::string_view &path) : ObjectCommand(scene, 0), m_path(path) {}
    virtual bool execute() override;
private:
    std::string_view m_path{};
};
