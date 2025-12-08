#include "DrawVisitor.hpp"

#include <utility>
#include <unordered_map> 
#include <iostream>
#include <numeric>
#include <format>
#include <ranges>
#include <fstream>
#include <optional>

#include "utils.hpp"

#define DEBUG_SHADOW

constexpr float MIN_LIGHT_INTENSITY = 0.3f;
constexpr float SHADOW_INTENSITY = 0.3f;


DrawVisitor::DrawVisitor(const std::shared_ptr<BaseDrawer> &drawer) : m_drawer(drawer)
{
    m_zbuffer.fill(std::numeric_limits<int>::max());
}

DrawVisitor::DrawVisitor(const std::shared_ptr<BaseDrawer> &drawer, const ICameraPtr &camera) : DrawVisitor(drawer)
{
    m_camera = camera;
}

void DrawVisitor::_reset_states()
{
    m_zbuffer.fill(std::numeric_limits<int>::max());
    m_lights.clear();
    m_polys.clear();
    m_offset = { 0, 0, 0 };
}

void DrawVisitor::_processScene(const Scene &scene, ePreprocessStage stage)
{
    m_preprocessing = stage;
    m_projection_mx = m_camera->getTransformMatrix();
    for (auto &obj : scene)
    {
        if (!obj->m_props.m_is_visible)
            continue;
        m_context = obj->m_props.m_transformation;
        obj->m_object->accept(*this);
    }
}

void DrawVisitor::visit(const Scene &scene) 
{
    _reset_states();
    m_draw_shadows = scene.get_is_shadows_enabled();
    m_offset = (Vector3d(m_drawer->getWidth() / 2, m_drawer->getHeight() / 2, 0) - scene.bbox().center);
    auto start = time_now();
    
    _processScene(scene, ePreprocessStage::collect_lights);
    std::sort(std::begin(m_polys), std::end(m_polys), [&](const auto &a, const auto &b) {
        return (a.bbox().center - m_lights[0]->getCenter()).length() < (b.bbox().center - m_lights[0]->getCenter()).length();
    }
    );
    _processScene(scene, ePreprocessStage::draw);
   
    // _calc_shadow_volume(scene);
    // _processScene(scene, ePreprocessStage::calculate_shadows);
    m_drawer->draw();

    //std::cout << std::format("Scene rendered in {} us\n", time_now() - start);
}

Mesh DrawVisitor::_mesh_to_wcs(const Mesh &mesh, const Matrix4d &transofrmation)
{
    const Matrix4d matr = m_context * transofrmation * m_projection_mx;
    const auto new_mesh = (mesh * matr) + m_offset;

    /*m_scales.xmax = std::max(m_scales.xmax, new_mesh.bbox().xmax);
    m_scales.xmin = std::min(m_scales.xmin, new_mesh.bbox().xmin);
    m_scales.ymax = std::max(m_scales.ymax, new_mesh.bbox().ymax);
    m_scales.ymin = std::min(m_scales.ymin, new_mesh.bbox().ymin);
    m_scales.zmax = std::max(m_scales.zmax, new_mesh.bbox().zmax);
    m_scales.zmin = std::min(m_scales.zmin, new_mesh.bbox().zmin);*/

    return new_mesh;
}

float DrawVisitor::_calc_light_intensity(const Poly &poly, const Vector3d &norm, int x, int y, float z)
{
    float intensity = 0;
    for (const auto &light : m_lights)
    {
        bool is_shadowed = false;
        const Vector3d lightDir = (Vector3d(x, y, z) - light->getCenter()).normalized();
        //m_drawer->addLine(light->getCenter(), light->getCenter() + lightDir * 250, { 0, 255, 0 });
        if (m_draw_shadows)
        {
            for (const auto& _poly : m_polys)
            {
                if (_poly == poly)
                    continue;
                //m_drawer->addLine(poly.bbox().center, poly.bbox().center + poly.normal().normalized() * 50, { 0, 255, 0 });
                const auto intersection = _poly.intersect(light->getCenter(), lightDir);
                if (intersection.has_value())
                {
                    //m_drawer->addLine(light->getCenter(), intersection.value(), {0, 255, 0});
                    if (std::abs(light->getCenter().z() - intersection.value().z()) < std::abs(light->getCenter().z() - z))
                    {
                        is_shadowed = true;
                        break;
                    }
                }
            }
        }
        if (is_shadowed)
        {
            intensity = MIN_LIGHT_INTENSITY;
            break;
        }
        intensity += Vector3d::dotProduct(norm, lightDir);
    }
    return std::max(intensity, MIN_LIGHT_INTENSITY);
}

bool DrawVisitor::drawMesh(const Mesh &mesh, bool is_light_source)
{
    for (auto &poly : mesh)
    {
        const auto norm = -poly.normal().normalized();
        /*m_drawer->addLine(poly.bbox().center, poly.bbox().center + poly.normal().normalized() * 50, {0, 255, 0});
        for (size_t i = 0; i < poly.size(); i++)
        {
            size_t j = (i + 1) % poly.size();
            m_drawer->addLine(poly[i], poly[j], { 0, 255, 255 });
        }*/
        poly.for_each_pixel([&](int x, int y, float z) {
                if (y >= m_drawer->getHeight() || x >= m_drawer->getWidth())
                    return;
                if (m_zbuffer(y, x) < z)
                    return;
                m_zbuffer(y, x) = z;
                float I = MIN_LIGHT_INTENSITY;
                
                if (is_light_source)
                    I = 1.0f;
                else
                {
                    if (m_lights.size() > 0)
                        I = _calc_light_intensity(poly, norm, x, y, z);
                }

                m_drawer->addPoint(Point3D(x, y, z), poly.getColor() * I);
            }
        );
    }
    return true;
}

void DrawVisitor::visit(const MeshObject& model)
{
    if (m_preprocessing == ePreprocessStage::collect_lights)
    {
        for (const auto& poly : _mesh_to_wcs(model.getMesh(), model.getTransformMatrix()))
            m_polys.push_back(poly);
    }
    if (m_preprocessing == ePreprocessStage::draw)
    {
        drawMesh(_mesh_to_wcs(model.getMesh(), model.getTransformMatrix()), false);
    }
}

void DrawVisitor::visit(const MeshLight &model)
{
    if (m_preprocessing == ePreprocessStage::collect_lights)
    {
        m_lights.push_back(std::make_shared<MeshLight>(_mesh_to_wcs(model.getMesh(), model.getTransformMatrix())));
    }
    if (m_preprocessing == ePreprocessStage::draw)
    {
        drawMesh(_mesh_to_wcs(model.getMesh(), model.getTransformMatrix()), true);
    }
}

void DrawVisitor::visit(const ObjectComposite &composite)
{
}

void DrawVisitor::setCamera(const ICameraPtr &camera)
{
    m_camera = camera;
}

void DrawVisitor::visit(const ICamera &camera) 
{
}
