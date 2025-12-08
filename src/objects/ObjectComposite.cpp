#include "ObjectComposite.hpp"

ObjectComposite::ObjectComposite(std::shared_ptr <BaseObject> &object) 
{
    m_elements.push_back(object);
    updateCenter();
}

ObjectComposite::ObjectComposite(const std::vector<std::shared_ptr<BaseObject>> &objects) 
{
    m_elements = objects;
    updateCenter();
}

void ObjectComposite::accept(BaseVisitor &v) 
{
    BaseObject::accept(v);
}

int ObjectComposite::add(const std::shared_ptr<BaseObject> &object)
{
    m_elements.push_back(object);
    updateCenter();
    return true;
}

bool ObjectComposite::remove(int objectId) 
{
    return BaseObject::remove(objectId);
}

void ObjectComposite::updateCenter() 
{
    m_center = Vector3d(0, 0, 0);

    for (const auto &element : m_elements)
        m_center += element->getCenter();

    m_center = Vector3d(m_center.x() / m_elements.size(),
                    m_center.y() / m_elements.size(),
                    m_center.z() / m_elements.size());
}

Vector3d ObjectComposite::getCenter() 
{
    return m_center;
}

void ObjectComposite::transform(const Matrix4d &mx, const Vector3d &center) 
{
    for (const auto &object : m_elements) {
        object->updateCenter();
        object->transform(mx, center);
    }
}

std::shared_ptr<BaseObject> ObjectComposite::getObject(int id) const
{
    return BaseObject::getObject(id);
}
