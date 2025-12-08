#pragma once
#include <memory>

#include "AbstractFactory.hpp"
#include "drawer/Qt/QtFactory.hpp"

class DrawerSolution
{
public:
    DrawerSolution() = default;
    template<class Tfactory, class ...Args>
    static std::unique_ptr<BaseDrawer> create(Args &&...args)
    {
        static_assert(std::is_base_of<AbstractFactory, Tfactory>::value, "Tfactory must be derived from AbstractFactory");
        std::shared_ptr<AbstractFactory> factory = std::make_shared<Tfactory>(std::forward<Args>(args)...);
        return factory->create();
    }
};
