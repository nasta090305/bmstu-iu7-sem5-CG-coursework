#include "CameraFactory.hpp"
#include "objects/camera/FPVCamera/FPVCamera.hpp"

std::shared_ptr<ICamera> CameraFactory::create(const CameraType &cameraType)
{
    if (cameraType == CameraType::FPV_CAM)
        return std::make_shared<FPVCamera>(Vector3d(0, 0, -500), Vector3d(0, 0, 0));

    return nullptr;
}
