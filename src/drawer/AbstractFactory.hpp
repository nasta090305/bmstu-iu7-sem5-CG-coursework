#ifndef ABSTARACTFACTORY_HPP
#define ABSTARACTFACTORY_HPP

#include <memory>

#include "BaseDrawer.hpp"


class AbstractFactory
{
public:
    AbstractFactory() = default;
    virtual ~AbstractFactory() = default;
    virtual std::unique_ptr<BaseDrawer> create() = 0;
};

#endif
