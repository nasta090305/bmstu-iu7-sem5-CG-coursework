#include "Scene.hpp"
#include "exceptions.hpp"
#include "visitors/draw/DrawVisitor.hpp"
#include "load/ObjectCreatorSolution.hpp"
#include "animation/AnimationManager.hpp"
#include "animation/BaseAnimation.hpp"

void Scene::accept(BaseVisitor &v) 
{
    v.visit(*this);
}

bool Scene::draw()
{
    if (!m_drawer)
        return false;

    m_drawer->clear();
    m_drawVisitor->visit(*this);
    return true;
}

Scene::object_collection Scene::getObjects() const
{
    return m_objects;
}

Scene::value_type Scene::getObject(size_t objectId) const
{
    for (const auto &object : m_objects)
        if (object->getId() == objectId)
            return object;
    return nullptr;
}

bool Scene::removeObject(const size_t id) 
{
    for (auto iter = m_objects.begin(); iter < m_objects.end(); iter++)
        if ((*iter)->getId() == id) {
            m_objects.erase(iter);
            return true;
        }
    return false;
}

Scene::value_type Scene::getActiveCamera() const
{
    return m_active_cam;
}

void Scene::setActiveCamera(size_t cameraId)
{
    auto object = getObject(cameraId);
    if (!object)
        throw CameraException("Cant load camera");

    if (!std::dynamic_pointer_cast<ICamera>(object->m_object))
        throw CameraException("Cant load camera");

    m_active_cam = object;
    std::static_pointer_cast<DrawVisitor>(m_drawVisitor)->setCamera(std::dynamic_pointer_cast<ICamera>(m_active_cam->m_object));
}

size_t Scene::loadObject(const std::string_view &path)
{
    auto source = ObjectCreatorSolution::create(path);
    if (!source)
        throw CameraException("Cant load camera");
    auto model = source->load();
    return addObject(model);
}

size_t Scene::addObject(const value_type &obj)
{
    m_objects.push_back(obj);
    obj->setId(m_objects.size());
    updateBbox(obj);
    return obj->getId();
}

size_t Scene::addObject(const BaseObjectPtr &obj)
{
    ObjectMeta::ObjectProps props("", true, Transformation::getResultMatrix(obj->getCenter(), { 1, 1, 1 }, { 0, 0, 0 }));
    return addObject(std::make_shared<ObjectMeta>(props, obj, nullptr));
}

Scene::iterator Scene::begin() 
{
    return m_objects.begin();
}

Scene::const_iterator Scene::begin() const 
{
    return m_objects.begin();
}

Scene::iterator Scene::end() 
{
    return m_objects.end();
}

Scene::const_iterator Scene::end() const 
{
    return m_objects.end();
}

void Scene::updateBbox(const std::shared_ptr<ObjectMeta> &obj)
{
    const auto box = obj->m_object->bbox();
    m_bbox.xmax = std::max(m_bbox.xmax, box.xmax);
    m_bbox.xmin = std::min(m_bbox.xmin, box.xmin);
    m_bbox.ymax = std::max(m_bbox.ymax, box.ymax);
    m_bbox.ymin = std::min(m_bbox.ymin, box.ymin);
}

void Scene::moveObject(int objectId, const Vector3d &param)
{
    auto object = getObject(objectId);
    object->m_object->getTransformMatrix() *= Transformation::getMoveMatrix(param);
    updateBbox(object);
}

void Scene::rotateObject(int objectId, const Vector3d &param)
{
    auto object = getObject(objectId);
    //object->m_object->getTransformMatrix() *= Transformation::getRotationMatrix(param);
    object->m_props.m_transformation *= Transformation::getRotationMatrix(param);
    updateBbox(object);
}

void Scene::scaleObject(int objectId, const Vector3d &param)
{
    auto object = getObject(objectId);
    object->m_object->getTransformMatrix() *= Transformation::getScaleMatrix(param);
    updateBbox(object);
}

Bbox3d Scene::bbox() const
{
    return m_bbox;
}

AnimationManagerPtr Scene::getAnimationManager()
{
    return std::make_shared<AnimationManager>(shared_from_this());
}

void Scene::setDrawer(const std::shared_ptr<BaseDrawer> &drawer)
{
    m_drawer = drawer;
    m_drawVisitor = std::make_shared<DrawVisitor>(m_drawer);
}

void Scene::getPrevState(int objectId)
{
    auto snapshot = snapshoter.getSnapshot(objectId);
    auto obj = getObject(objectId);

    obj->m_object->restoreState(snapshot);
}

void Scene::saveState(int objectId)
{
    auto obj = getObject(objectId);
    auto data = Snapshoter::saveData(obj->m_object, obj->m_object->createMemento());
    snapshoter.setSnapshot(objectId, data);
}

std::shared_ptr<Scene> Scene::clone() const
{
    auto scene = std::shared_ptr<Scene>(new Scene(*this));
    for (auto &obj : *scene)
    {
        obj->m_object.reset();
        obj->m_object = obj->m_object->clone();
    }
    return scene;
}

size_t Scene::size() const
{
    return m_objects.size();
}
