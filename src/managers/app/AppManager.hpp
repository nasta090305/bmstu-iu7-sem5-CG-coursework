#pragma once
#include <memory>

#include "App/App.hpp"
#include "managers/BaseManager.hpp"

class AppManager : public BaseManager
{
public:
    AppManager() : m_app(std::make_shared<App>()) {};
    ~AppManager() override = default;
    AppManager(const AppManager &) = delete;
    AppManager &operator=(const AppManager &) = delete;

    std::shared_ptr<App> getApp() const;
    void setApp(const std::shared_ptr<App> &scene);

private:
    std::shared_ptr<App> m_app;
    // size_t m_activeSceneId = -1;
};
