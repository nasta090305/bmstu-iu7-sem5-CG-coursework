#include "Bulb.hpp"

Vector3d LightSource::getColor() const
{
	return m_color;
}

double LightSource::getIntensity() const
{
	return m_intensity;
}
