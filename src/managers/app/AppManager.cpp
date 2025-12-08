#include "AppManager.hpp"

std::shared_ptr<App> AppManager::getApp() const
{
    return m_app;
}

void AppManager::setApp(const std::shared_ptr<App> &app)
{
    m_app = app;
}
