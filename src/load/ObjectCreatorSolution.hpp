#pragma once
#include "sources/BaseObjectCreator.hpp"
#include "load/builders/BaseObjectBuilder.hpp"

#include <string>

class ObjectCreatorSolution
{
public:
    ObjectCreatorSolution() = default;
    virtual ~ObjectCreatorSolution() = default;

    static std::shared_ptr<BaseObjectLoader> create(const std::string_view &path);
};
