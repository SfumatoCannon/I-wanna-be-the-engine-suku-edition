#pragma once
#include <d2d1helper.h>

namespace suku
{
	class Vector;

	class Transform
	{
	public:
		const D2D1::Matrix3x2F& getMatrix() const { return matrix_;}

		Transform() { matrix_ = D2D1::Matrix3x2F::Identity(); }
		Transform(D2D1::Matrix3x2F _matrix) { matrix_ = _matrix; }
		static Transform Identity() { return Transform(); }

		bool isIdentity()const { return matrix_.IsIdentity(); }

		void transformPoint(float* _x, float* _y);
		Vector transformPoint(float _x, float _y);
		Transform invertTransform()const;

		Transform operator +(const Transform& _x)const;	//recommend using this
		Transform operator *(const Transform& _x)const;
		void operator =(Transform _x);
	private:
		D2D1::Matrix3x2F matrix_;
	};

	Transform translation(float _shiftX, float _shiftY);
	Transform rotation(float _rotateCenterX, float _rotateCenterY, float _angle);
	Transform scale(float _centerX, float _centerY, float _scale);
	Transform scale(float _centerX, float _centerY, float _scaleX, float _scaleY);
	Transform skew(float _centerX, float _centerY, float _angleX, float _angleY);

	Transform linearInterpolate(Transform _from, Transform _to, float _t);
}