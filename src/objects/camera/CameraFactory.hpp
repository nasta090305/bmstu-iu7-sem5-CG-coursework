#pragma once
#include "ICamera.hpp"

enum class CameraType
{
    FPV_CAM
};

class CameraFactory 
{
public:
    CameraFactory() = delete;
    ~CameraFactory() = delete;
    CameraFactory(CameraFactory&) = delete;
    static std::shared_ptr<ICamera> create(const CameraType &cameraType);
};
