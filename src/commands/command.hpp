#pragma once
#include <memory>
#include <app/App.hpp>

class BaseCommand
{
public:
    BaseCommand() = default;
    BaseCommand(const std::shared_ptr<Scene> &scene) : m_scene(scene) {};
    ~BaseCommand() = default;

    virtual bool execute() = 0;
    virtual int getResult() = 0;
protected:
    std::shared_ptr<Scene> m_scene;
};
