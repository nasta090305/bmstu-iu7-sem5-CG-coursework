#include "MeshLight.hpp"

std::shared_ptr<BaseObject> MeshLight::clone() const
{
	return std::shared_ptr<MeshLight>(new MeshLight(*this));
}

Vector3d MeshLight::getColor() const
{
	return m_color;
}

double MeshLight::getIntensity() const
{
	return m_intensity;
}
