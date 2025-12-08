#include "ObjectCreatorSolution.hpp"
#include "sources/MeshObjectCreator.hpp"

std::shared_ptr<BaseObjectLoader> ObjectCreatorSolution::create(const std::string_view &path)
{
    std::filesystem::path _path(path);
    if (_path.extension().string() == ".yaml")
    {
        return std::make_shared<MeshObjectLoader>(path);
    }
    return nullptr;
}
