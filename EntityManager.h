#pragma once

#include "Entity.h"
#include <vector>
#include <map>
#include <memory>
class EntityManager
{
private:
	std::vector<std::shared_ptr<Entity>> m_entities;
	std::vector<std::shared_ptr<Entity>> m_toAdd;
	std::map<std::string, std::vector<std::shared_ptr<Entity>>> m_entityMap;

	int m_totalentities = 0;

public :
	std::shared_ptr<Entity> addEntity(const std::string& tag) {
		auto entity = std::make_shared<Entity>(m_totalentities++, tag);

		m_toAdd.push_back(entity);
		return entity;
	}

	void update() {

		for (auto it = m_entities.begin(); it != m_entities.end();) {

			if (!(*it)->getIsActive()) {
				it = m_entities.erase(it);
			}
			else {
				++it;
			}

		}


		for (auto& pair : m_entityMap) {
			{
				auto& vec = pair.second;
				for (auto it = vec.begin(); it != vec.end();) {
					if (!(*it)->getIsActive()) {
						it = vec.erase(it);
					}
					else {
						++it;
					}
				}
			}
			
		}
		for (auto& entity : m_toAdd) {
			m_entities.push_back(entity);
			m_entityMap[entity->getTag()].push_back(entity);

		}
		m_toAdd.clear();
	}

	const std::vector<std::shared_ptr<Entity>>& getEntities() const {
		return m_entities;
	}

	const std::vector<std::shared_ptr<Entity>>& getEntityMap(const std::string& tag) {
		return m_entityMap[tag];
	}
};

