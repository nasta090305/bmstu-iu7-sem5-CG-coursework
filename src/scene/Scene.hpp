#pragma once
#include <memory>
#include <string>

#include "objects/BaseObject.hpp"
#include "objects/camera/ICamera.hpp"
#include "drawer/BaseDrawer.hpp"
#include "history/Snapshoter.hpp"

class BaseAnimation;
class AnimationManager;
using AnimationManagerPtr = std::shared_ptr<AnimationManager>;

class Scene : public std::enable_shared_from_this<Scene>
{
public:
    struct ObjectMeta 
    {
        struct ObjectProps
        {
            ObjectProps(const std::string &name, bool is_visible, const Matrix4d &transformation) : m_name(name), m_is_visible(is_visible), m_transformation(transformation){}
            size_t m_id{};
            std::string m_name{};
            bool m_is_visible{};
            Matrix4d m_transformation;
        } m_props;

        ObjectMeta(const ObjectProps &props, const BaseObjectPtr &object, const std::shared_ptr<BaseAnimation> &animation) : m_props(props), m_object(object), m_animation(animation) {}

        BaseObjectPtr m_object;
        std::shared_ptr<BaseAnimation> m_animation;

        size_t getId() const { return m_props.m_id; }
        void setId(size_t id) { m_props.m_id = id; }
    };
public:
    using value_type = std::shared_ptr<ObjectMeta>;
    using reference = value_type&;
    using const_reference = const value_type&;

    using object_collection = std::vector<value_type>;
    using iterator = object_collection::iterator;
    using const_iterator = object_collection::const_iterator;
    
public:
    Scene() = default;
    Scene(const Scene&) = default;
    Scene(Scene&&) = default;
    ~Scene() = default;

    Scene &operator=(const Scene &scene) { m_objects = scene.m_objects; return *this; }

    void accept(BaseVisitor &v);

    size_t loadObject(const std::string_view &path);
    size_t addObject(const value_type &obj);
    size_t addObject(const BaseObjectPtr &obj);

    value_type getObject(size_t objectId) const;
    object_collection getObjects() const;

    bool removeObject(size_t id);

    value_type getActiveCamera() const;
    void setActiveCamera(size_t cameraId);

    void moveObject(int objectId, const Vector3d &param);
    void rotateObject(int objectId, const Vector3d &param);
    void scaleObject(int objectId, const Vector3d &param);

    Bbox3d bbox() const;

    AnimationManagerPtr getAnimationManager();

    void setDrawer(const std::shared_ptr<BaseDrawer> &drawer);
    bool draw();

    // Save object states
    void getPrevState(int objectId);
    void saveState(int objectId);
    std::shared_ptr<Scene> clone() const;

    size_t size() const;

    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;

    bool get_is_shadows_enabled() const { return m_is_shadows_enabled; }
    void set_is_shadows_enabled(bool is_shadows_enabled) { m_is_shadows_enabled = is_shadows_enabled; }
protected:
    void updateBbox(const std::shared_ptr<ObjectMeta> &);
protected:
    Snapshoter snapshoter;
    object_collection m_objects;
    value_type m_active_cam;
    Bbox3d m_bbox;
    bool m_is_shadows_enabled = false;
    std::shared_ptr<BaseDrawer> m_drawer;
    std::shared_ptr<BaseVisitor> m_drawVisitor;
};

template <typename T>
std::vector<Scene::ObjectMeta> get_objects(const Scene &scene)
{
    std::vector<Scene::ObjectMeta> objects;
    for (const auto &obj : scene)
    {
        //if (T::_compile_time_id == obj->m_object->get_compile_time_id())
        if (std::dynamic_pointer_cast<T>(obj->m_object))
            objects.push_back(*obj);
    }
    return objects;
}
