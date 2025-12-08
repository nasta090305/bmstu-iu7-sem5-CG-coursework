#pragma once
#include <memory>

#include "visitors/BaseVisitor.hpp"
#include "drawer/BaseDrawer.hpp"

#include "objects/ObjectComposite.hpp"
#include "objects/camera/ICamera.hpp"
#include "objects/MeshObject/MeshObject.hpp"
#include "objects/MeshObject/MeshLight.hpp"
#include "scene/Scene.hpp"

#include "thread_pool.hpp"

enum class ePreprocessStage
{
    begin = 0,
    update_scales,
    collect_lights,
    calculate_shadows,
    draw,
    _count
};

class DrawVisitor : public BaseVisitor
{
public:
    DrawVisitor(const std::shared_ptr<BaseDrawer> &drawer);
    DrawVisitor(const std::shared_ptr<BaseDrawer> &drawer, const ICameraPtr &camera);
    void setCamera(const ICameraPtr &camera);

    void visit(const Scene &scene) override;
    void visit(const ObjectComposite &composite) override;
    void visit(const MeshObject &model) override;
    void visit(const MeshLight &model) override;
    void visit(const ICamera &camera) override;
private:
    void _reset_states();
    void _processScene(const Scene &scene, ePreprocessStage stage);
    float _calc_light_intensity(const Poly& poly, const Vector3d& norm, int x, int y, float z);
private:
    // Mesh
    bool drawMesh(const Mesh &mesh, bool is_light_source);
    Mesh _mesh_to_wcs(const Mesh &mesh, const Matrix4d &transofrmation);
private:
    fthread_pool<task_t, 500> m_thread_pool{4};
    std::shared_ptr<BaseDrawer> m_drawer;

    // Shadow
    std::vector<Poly> m_polys;
    bool m_draw_shadows = false;
    // Scene
    ICameraPtr m_camera;
    Matrix4d m_context{};
    Matrix4d m_projection_mx{};
    std::vector<ISourcePtr> m_lights;
    Vector3d m_offset;
    Bbox3d m_scales;

    // Processing
    ePreprocessStage m_preprocessing{ePreprocessStage::draw};
    
    QGenericMatrix<1000, 1000, float> m_zbuffer{};
    QGenericMatrix<1000, 1000, int> m_stencil_buffer{};
};
