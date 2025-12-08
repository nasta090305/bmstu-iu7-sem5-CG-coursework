#pragma once

#include "commands/command.hpp"
//#include "managers/ManagerSolution.hpp"
//
//class SceneRenderCommand : public BaseCommand<SceneRenderCommand>
//{
//    friend class BaseCommand<SceneRenderCommand>;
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
//    constexpr explicit SceneLoadCommand(const std::string_view &path)
//    {
//        m_path = path;
//    };
//
//private:
//    std::string_view m_path;
//    int m_objectId{};
//
//    bool _execute();
//    constexpr int _getResult() const
//    {
//        return m_objectId;
//    };
//};
//
//class SceneDeleteCommand : public BaseCommand<SceneDeleteCommand>
//{
//    friend class BaseCommand<SceneDeleteCommand>;
//
//public:
//    SceneDeleteCommand() = delete;
//    constexpr explicit SceneDeleteCommand(int id)
//    {
//        m_objectId = id;
//    };
//
//private:
//    int m_objectId{};
//
//    bool _execute() const;
//    constexpr int _getResult() const
//    {
//        return m_objectId;
//    };
//};
