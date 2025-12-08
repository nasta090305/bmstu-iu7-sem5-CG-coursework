#pragma once
#include <memory>
#include <iostream>

#include <yaml-cpp/yaml.h>

#include "objects/MeshObject/MeshObject.hpp"
#include "load/builders/SceneBuilder.hpp"
#include "load/ObjectCreatorSolution.hpp"
#include "load/sources/BaseAnimationLoader.hpp"

class SceneCreator
{
public:
    SceneCreator() = default;
    SceneCreator(const std::string_view &path, const std::shared_ptr<SceneBuilder> &builder) : m_path(path), m_builder(builder) {};
    ~SceneCreator() = default;

    std::shared_ptr<Scene> load() const
    {
        // !!! FIXME !!!
        std::shared_ptr<Scene> scene = std::make_shared<Scene>();
        YAML::Node config = YAML::LoadFile(m_path.data());
        std::cout << config;
        for (const auto &node : config["scene"])
        {
            const auto path = node["filepath"].as<std::string>();
            const auto name = node["name"].as<std::string>();

            auto v_position = node["position"].as<std::vector<double>>();
            const auto position = Vector3d(v_position[0], v_position[1], v_position[2]);

            v_position = node["rotation"].as<std::vector<double>>();
            const auto rotation = Vector3d(v_position[0], v_position[1], v_position[2]);

            v_position = node["scale"].as<std::vector<double>>();
            const auto scale = Vector3d(v_position[0], v_position[1], v_position[2]);
            
            std::shared_ptr<BaseAnimation> animation = nullptr;
            if (node["animation"])
            {
                const auto animation_loader = AnimationLoaderDispatcher::dispatch(node["animation"]["type"].as<int>());
                animation = animation_loader->load(node["animation"]);
            }

            const auto source = ObjectCreatorSolution::create(path);
            const auto model = source->load();

            Scene::ObjectMeta::ObjectProps props(name, true, Transformation::getResultMatrix(position, scale, rotation));
            scene->addObject(std::make_shared<Scene::ObjectMeta>(props, model, animation));
        }
        return scene;
    };
protected:
    std::string_view m_path;
    std::shared_ptr<SceneBuilder> m_builder;
};
