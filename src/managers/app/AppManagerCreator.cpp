#include "AppManagerCreator.hpp"
#include "AppManager.hpp"

void AppManagerCreator::create()
{
    static auto manager = std::make_shared<AppManager>();
    singleton = manager;
}

std::shared_ptr<AppManager> AppManagerCreator::get()
{
    if (not singleton) 
        create();
    return singleton;
}