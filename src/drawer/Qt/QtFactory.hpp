#ifndef QTFACTORY_H
#define QTFACTORY_H

#include <QGraphicsScene>
#include <memory>

#include "drawer/AbstractFactory.hpp"


class QtFactory : public AbstractFactory
{
public:
    explicit QtFactory(const std::shared_ptr<QGraphicsScene>& scene);
    std::unique_ptr<BaseDrawer> create() override;

private:
    std::shared_ptr<QGraphicsScene> _scene{};
};

#endif // QTFACTORY_H
