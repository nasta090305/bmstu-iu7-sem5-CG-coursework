#pragma once
#include <memory>
#include "managers/app/AppManager.hpp"


class ManagerSolution
{
public:
    ManagerSolution() = delete;
    ~ManagerSolution() = delete;
    ManagerSolution(ManagerSolution &) = delete;

    static std::shared_ptr<AppManager> getAppManager();
};
