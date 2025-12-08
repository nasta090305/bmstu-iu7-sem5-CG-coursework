#pragma once
#include <string>

#include "objects/BaseObject.hpp"
#include "commands/facade.hpp"
#include "types.hpp"
#include <app/App.hpp>

class Interface {
public:
    explicit Interface(const std::shared_ptr<App> &app) : m_app(app) {};

    void draw();
    int loadScene(const std::string &path);
    int setScene(int objectId);
    void deleteScene(int objectId);

    int loadObject(const std::string &path);
    void deleteObject(int objectId);
    void deleteAllObject();

    void moveObject(int objectId, const Vector3d &param);
    void rotateObject(int objectId, const Vector3d &param);
    void scaleObject(int objectId, const Vector3d &param);

    void moveAllObject(const Vector3d &param);
    void rotateAllObject(const Vector3d &param);
    void scaleAllObject(const Vector3d &param);

    bool hasObjectId(int objectId);
    bool hasCameraId(int cameraId);

    int newCamera();
    void deleteCamera(int cameraId);

    void setActiveCamera(int cameraId);
    void moveCamera(int cameraId, const Vector3d &param);
    void rotateCamera(int cameraId, const Vector3d &param);

    void saveState(int objectId);
    void restoreState(int objectId);
    void restoreAllState();
private:
    Facade facade;
    std::shared_ptr<App> m_app;
};
