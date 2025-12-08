#include "ManagerSolution.hpp"
#include "managers/app/AppManagerCreator.hpp"


std::shared_ptr<AppManager> ManagerSolution::getAppManager()
{
    return AppManagerCreator().get();
}
