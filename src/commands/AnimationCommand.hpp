#pragma once
#include "commands/command.hpp"

#include <string>

//class AnimationStartCommand : public BaseCommand<AnimationStartCommand>
//{
//    friend class BaseCommand<AnimationStartCommand>;
//private:
//    bool _execute() const;
//    bool _getResult() const { return 0; };
//};
//
//class AnimationStopCommand : public BaseCommand<AnimationStopCommand>
//{
//    friend class BaseCommand<AnimationStopCommand>;
//
//public:
//    AnimationStopCommand() = delete;
//    explicit AnimationStopCommand(const std::string_view &path)
//    {
//        m_path = path;
//    };
//
//private:
//    std::string_view m_path;
//    int m_objectId{};
//
//    bool _execute();
//    int _getResult() const
//    {
//        return m_objectId;
//    };
//};
//
//class AnimationUpdateCommand : public BaseCommand<AnimationUpdateCommand>
//{
//    friend class BaseCommand<AnimationUpdateCommand>;
//
//public:
//    AnimationUpdateCommand() = delete;
//    explicit AnimationUpdateCommand(int id)
//    {
//        m_objectId = id;
//    };
//
//private:
//    int m_objectId{};
//
//    bool _execute() const;
//    int _getResult() const
//    {
//        return m_objectId;
//    };
//};
