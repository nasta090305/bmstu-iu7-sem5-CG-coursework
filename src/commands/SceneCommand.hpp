//#pragma once
//
//#include "commands/command.hpp"
//#include "managers/ManagerSolution.hpp"
//
//class SceneCommand : public BaseCommand
//{
//public:
//    CameraCommand(const std::shared_ptr<Scene> &scene, int camera_id) : BaseCommand(scene), m_cameraId(camera_id) {};
//    virtual int getResult() override { return m_cameraId; };
//protected:
//    int m_cameraId = -1;
//};
//
//
//class SceneRenderCommand : public BaseCommand<SceneRenderCommand>
//{
//    friend class BaseCommand<SceneRenderCommand>;
//public:
//    explicit SceneRenderCommand(const std::shared_ptr<App> &app) : BaseCommand(app) {}
//private:
//    bool _execute() const;
//    bool _getResult() const { return 0; };
//};
//
//class SceneLoadCommand : public BaseCommand<SceneLoadCommand>
//{
//    friend class BaseCommand<SceneLoadCommand>;
//
//public:
//    SceneLoadCommand() = delete;
//    SceneLoadCommand(const std::shared_ptr<App> &app, const std::string_view &path) : BaseCommand(app), m_path(path) {}
//
//private:
//    std::string_view m_path;
//    int m_objectId{};
//
//    bool _execute();
//    int _getResult() const { return m_objectId; };
//};
//
//class SceneDeleteCommand : public BaseCommand<SceneDeleteCommand>
//{
//    friend class BaseCommand<SceneDeleteCommand>;
//
//public:
//    SceneDeleteCommand() = delete;
//    SceneDeleteCommand(const std::shared_ptr<App> &app, int id) : BaseCommand(app), m_objectId(id) {}
//
//private:
//    int m_objectId{};
//
//    bool _execute() const;
//    int _getResult() const { return m_objectId; };
//};
