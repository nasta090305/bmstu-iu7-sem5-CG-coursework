//#pragma once
//#include "load/sources/BaseObjectCreator.hpp"
//#include "load/builders/MeshObjectBuilder.hpp"
//#include "load/builders/MeshLightBuilder.hpp"
//#include <yaml-cpp/yaml.h>
//
//class MeshObjectLoader : public BaseObjectLoader //<MeshObjectCreator, MeshObject>
//{
//public:
//    ~MeshObjectLoader() = default;
//    MeshObjectLoader(const std::string_view &path) : m_path(path) {};
//
//    // FIXME !!!!!
//    BaseObjectPtr load()
//    {
//        const YAML::Node config = YAML::LoadFile(m_path.data());
//        
//        if (!config)
//        {
//            return nullptr;
//        }
//        const auto builder = BuilderDispatcher::dispatch(config["type"].as<int>());
//        for (const auto &i : config["vertices"])
//        {
//            auto tmp = i.as<std::vector<double>>();
//            builder->build(Vertex(tmp[0], tmp[1], tmp[2]));
//        }
//        for (const auto &i : config["polygons"])
//        {
//            PolyIds polygon = PolyIds(i["vertices"].as<std::vector<size_t>>());
//            auto color = i["color"].as<std::vector<unsigned int>>();
//            polygon.setColor({ uint16_t(color[0]), uint16_t(color[1]), uint16_t(color[2]) });
//            builder->build(polygon);
//        }
//        return builder->get();
//    }
//
//protected:
//    std::string m_path;
//};
