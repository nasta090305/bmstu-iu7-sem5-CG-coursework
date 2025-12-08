#include "ObjectCommand.hpp"

#include <utility>

#include "managers/ManagerSolution.hpp"


bool ObjectDeleteCommand::execute() 
{
    m_scene->removeObject(m_objectId);
    return true;
}

bool ObjectMoveCommand::execute() 
{
    m_scene->moveObject(m_objectId, m_offset);
    return true;
}

bool ObjectRotateCommand::execute() 
{
    m_scene->rotateObject(m_objectId, m_rotation);
    return true;
}

bool ObjectScaleCommand::execute() 
{
    m_scene->scaleObject(m_objectId, m_scale);
    return true;
}

bool ObjectLoadCommand::execute()
{
    m_scene->loadObject(m_path);
    return true;
}
