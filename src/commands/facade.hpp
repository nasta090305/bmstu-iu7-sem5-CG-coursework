#pragma once
#include <memory>
#include "command.hpp"

class Facade
{
public:
    bool execute(const std::shared_ptr<BaseCommand> &command) { return command->execute(); };
};
