#pragma once

#include<cmath>

class Vec2
{

public:
	float x;
	float y;

	Vec2() {

		x = 0.0f;
		y = 0.0f;
	}
	Vec2(float m_x, float m_y) :x(m_x), y(m_y) {}

	Vec2 operator+(const Vec2& other) const {

		return Vec2(x + other.x, y + other.y);

	}

	Vec2 operator-(const Vec2& other) const {

		return Vec2(x - other.x, y - other.y);

	}
	Vec2 operator* (float scalar) const {

		return Vec2(x * scalar, y * scalar);

	}

	Vec2 operator/ (float scalar) const {

		return Vec2(x / scalar, y / scalar);

	}
	bool operator==(const Vec2& other) const {

		if (x == other.x && y == other.y) {
			return true;
		}
		else
			return false;

	}
	bool operator!=(const Vec2& other) const {

		if (x == other.x && y == other.y) {
			return false;
		}
		else
			return true;

	}

	Vec2& operator +=(const Vec2& other) {

		x = x + other.x;
		y = y + other.y;
		return *this;
	}
	Vec2& operator -=(const Vec2& other) {

		x = x - other.x;
		y = y - other.y;
		return *this;
	}

	Vec2& operator *=(float scalar) {

		x = x * scalar;
		y = y * scalar;
		return *this;
	}
	Vec2& operator /=(float scalar) {

		x = x / scalar;
		y = y / scalar;
		return *this;
	}

	float dist(const Vec2& other) const {

		return std::sqrt(((other.x - x) * (other.x - x)) + ((other.y - y) * (other.y - y)));

	}

	Vec2& normalize() {
		float length = std::sqrt(x * x + y * y);
		if (length != 0) {
			x /= length;
			y /= length;
		}
		return *this;
	}
};

