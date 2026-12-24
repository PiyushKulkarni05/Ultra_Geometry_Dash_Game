#pragma once

#include<string>
#include <memory>
#include "Components.h"
class Entity
{

private:
	int id;
	std::string tag;
	bool isactive;

public:

	std::shared_ptr<CTransform> m_transform = nullptr;
	std::shared_ptr<CShape> m_shape = nullptr;
	std::shared_ptr<CCollision> m_collision = nullptr;
	std::shared_ptr<CInput> m_input = nullptr;
	std::shared_ptr<CLifespan> m_lifespan = nullptr;
	std::shared_ptr<CScore> m_score = nullptr;
	
	Entity(int m_id, const std::string& m_tag):id(m_id),tag(m_tag),isactive(true) {}


	int getId() const {
		return id;
	}
	const std::string& getTag() const {
		return tag;
	}
	bool getIsActive() const{
		return isactive;
	}

	void destroy() {
		isactive = false;
	}
};

