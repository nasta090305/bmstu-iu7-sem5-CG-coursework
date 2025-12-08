#pragma once
#include "commands/command.hpp"

//class CameraCommand : public BaseCommand
//{
//public:
//    CameraCommand(const std::shared_ptr<Scene> &scene, int camera_id) : BaseCommand(scene), m_cameraId(camera_id) {};
//    virtual int getResult() override { return m_cameraId; };
//protected:
//    int m_cameraId = -1;
//};
//
//class SaveStateCommand : public BaseCommand<SaveStateCommand>
//{
//    friend class BaseCommand<SaveStateCommand>;
//
//public:
//    SaveStateCommand() = delete;
//    SaveStateCommand(const std::shared_ptr<App> &app, int id) : BaseCommand(app), m_objectId(id) {}
//private:
//    int m_objectId{};
//
//    bool _execute() const;
//    int _getResult() const { return m_objectId; };
//};
//
//class RestoreStateCommand : public BaseCommand<RestoreStateCommand>
//{
//    friend class BaseCommand<RestoreStateCommand>;
//
//public:
//    RestoreStateCommand() = delete;
//    RestoreStateCommand(const std::shared_ptr<App> &app, int id) : BaseCommand(app), m_objectId(id) {}
//private:
//    int m_objectId{};
//
//    bool _execute() const;
//    int _getResult() const { return m_objectId; };
//};
