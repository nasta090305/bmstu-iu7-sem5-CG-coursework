#pragma once
#include "types.hpp"
#include "Transform.hpp"

class Snapshot
{
    friend class BaseObject;
public:
    Snapshot() = delete;
    explicit Snapshot(Matrix4d data) : data_(data) {};

private:
    void setData(Matrix4d data)
    {
        data_ = data;
    }
    Matrix4d getData()
    {
        return data_;
    }

    Matrix4d data_;
};
