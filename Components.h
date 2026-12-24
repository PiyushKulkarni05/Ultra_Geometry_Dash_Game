#pragma once
#include "Vec2.h"
#include<SFML/Graphics.hpp>
class CTransform
{

public : 
	Vec2 pos;
	Vec2 velocity;
	float angle;


	CTransform(const Vec2& m_pos, const Vec2& m_velocity, float m_angle):pos(m_pos),velocity(m_velocity),angle(m_angle){}



};

class CShape
{

public:
	sf::CircleShape circle;

	CShape(float radius , int points , const sf::Color& color ,const sf::Color& outlinecolor , float Thickness)
		:circle(radius,points)
	{
		circle.setFillColor(color);
		circle.setOutlineColor(outlinecolor);
		circle.setOutlineThickness(Thickness);
		circle.setOrigin(radius, radius);
	}

};

class CCollision {
public:
	float radius;

CCollision(float m_radius):radius(m_radius){}

};


class CInput {
public:
	bool up = false;
	bool down = false;
	bool left = false;
	bool right = false;
	bool shoot = false;

	CInput(bool m_up,
	bool m_down,
	bool m_left,
	bool m_right,
	bool m_shoot):up(m_up), down(m_down), left(m_left), right(m_right), shoot(m_shoot){}
};

class CLifespan {
public:
	int lifespan;
	int remainingtime;
	CLifespan(int m_lifespan):lifespan(m_lifespan), remainingtime(m_lifespan){}

};

class CScore {
public:
	int score;

	CScore():score(0) {
		
	}
};