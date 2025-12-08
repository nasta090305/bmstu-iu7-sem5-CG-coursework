
#include "QtFactory.hpp"
#include "QtDrawer.hpp"

std::unique_ptr <BaseDrawer> QtFactory::create() {
    return std::unique_ptr<BaseDrawer>(new QtDrawer(_scene));
}

QtFactory::QtFactory(const std::shared_ptr<QGraphicsScene>& scene) {
    _scene = scene;
}
