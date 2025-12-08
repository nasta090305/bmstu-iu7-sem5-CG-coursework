#pragma once
#include "types.hpp"

class Transformation
{
public:
	static Matrix4d getMoveMatrix(const Vector3d &move_)
	{
		const Matrix4d model(1, 0, 0, 0,
			0, 1, 0, 0,
			0, 0, 1, 0,
			move_.x(), move_.y(), move_.z(), 1);
		return model;
	}

	static Matrix4d getScaleMatrix(const Vector3d &scale_)
	{
		return Matrix4d(scale_.x(), 0, 0, 0,
			0, scale_.y(), 0, 0,
			0, 0, scale_.z(), 0,
			0, 0, 0, 1);
	}

	static Matrix4d getRotationMatrix(const Vector3d &rotation_)
	{
		const Matrix4d model_x(1, 0, 0, 0,
			0, cos(qDegreesToRadians(rotation_.x())), -sin(qDegreesToRadians(rotation_.x())), 0,
			0, sin(qDegreesToRadians(rotation_.x())), cos(qDegreesToRadians(rotation_.x())), 0,
			0, 0, 0, 1);
		const Matrix4d model_y(cos(qDegreesToRadians(rotation_.y())), 0, sin(qDegreesToRadians(rotation_.y())), 0,
			0, 1, 0, 0,
			-sin(qDegreesToRadians(rotation_.y())), 0, cos(qDegreesToRadians(rotation_.y())), 0,
			0, 0, 0, 1);
		const Matrix4d model_z(cos(qDegreesToRadians(rotation_.z())), -sin(qDegreesToRadians(rotation_.z())), 0, 0,
			sin(qDegreesToRadians(rotation_.z())), cos(qDegreesToRadians(rotation_.z())), 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1);
		return model_x * model_y * model_z;
	}

	static Matrix4d getResultMatrix(const Vector3d &move, const Vector3d &scale, const Vector3d &rotation)
	{
		return getMoveMatrix(move) * getRotationMatrix(rotation) * getScaleMatrix(scale);
	}
};

//public:
//    Transformation() = default;
//
//    explicit Transformation(std::shared_ptr<Transformation> transformation);
//
//    Transformation(const Vector3d &move, const Vector3d &scale, const Vector3d &rotation);
//
//    Transformation operator+(const Vector3d& other) const;
//    Transformation operator/(const Vector3d& other) const;
//    Transformation operator*(const Vector3d& other) const;
//
//    Transformation& operator+=(const Vector3d& other);
//    Transformation& operator/=(const Vector3d& other);
//    Transformation& operator*=(const Vector3d& other);
//
//    Transformation operator+(const Transformation& other) const;
//    Transformation& operator+=(const Transformation& other);
//
//    Matrix4d operator*(const Transformation &other) const;
//    Matrix4d &operator*=(const Transformation &other);
//
//    Matrix4d getResultMatrix() const;
//
//    Matrix4d getMoveMatrix() const;
//    Matrix4d getRotationMatrix() const;
//    Matrix4d getScaleMatrix() const;
//
//    Vector3d getMoveData() const;
//    Vector3d getScaleData() const;
//    Vector3d getRotateData() const;
//
//private:
//    Vector3d move_{0, 0, 0};
//    Vector3d scale_{1, 1, 1};
//    Vector3d rotation_{0, 0, 0};
//};
