#pragma once

#include "Entity.h"
#include "Vec2.h"
#include "EntityManager.h"
#include "Components.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include<fstream>


struct PlayerConfigure {
	int SR, CR, FR, FG, FB, OR, OG, OB, OT, V; float S;
};

struct EnemyConfigure {
	int SR, CR, OR, OG, OB, OT, VMIN, VMAX, L, SI; float  SMIN, SMAX;
};

struct BulletConfigure {
	int SR, CR, FR, FG, FB, OR, OG, OB, OT, V, L; float  S;
};

class Game {
	sf::RenderWindow	m_window;
	EntityManager		m_entityManager;
	sf::Font			m_font;
	sf::Text			m_scoreText;
	sf::Text			m_coolDownText;
	sf::Text			m_controlsText;
	sf::Text			m_pauseText;
	PlayerConfigure		m_playerConfig;
	EnemyConfigure		m_enemyConfig;
	BulletConfigure		m_bulletConfig;
	int					m_score = 0;
	int					m_currentframe = 0;
	int					m_lastspawntime = 0;
	bool				m_paused = false;
	bool				m_isrunning = true;
	int					m_lastSpecialFrame = -600;
	int					m_specialCoolDown = 600;


	std::shared_ptr<Entity> m_player;

	void init(const std::string& configFile);
	void setPause(bool pause);


	//Systems
	void sMovement();
	void sCollision();
	void sRender();
	void sEnemySpawn();
	void sInput();
	void sLifespan();

	//spawners
	void spawnPlayer();
	void spawnEnemy();
	void spawnsmallEnemy(std::shared_ptr<Entity> enemy);
	void spawnBullet(std::shared_ptr<Entity> entity , const Vec2& mousePos);
	void spawnSpecialAttack();

public:
	Game(const std::string& configFile);
	void run();

};


