#pragma once
#include "AppManager.hpp"

class AppManagerCreator
{
public:
    std::shared_ptr<AppManager> get();
private:
    void create();
    std::shared_ptr<AppManager> singleton;
};
