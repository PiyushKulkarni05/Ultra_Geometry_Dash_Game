#include "Game.h"
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ctime>
#include <cmath>

Game::Game(const std::string& configFile) {
	init(configFile);
	spawnPlayer();
}

void Game::init(const std::string& configfile) {
	std::ifstream file(configfile);
	std::string token;
	srand(static_cast<unsigned>(time(nullptr)));

	while (file >> token) {
		if (token == "Window") {
			int w, h, fl, fs;
			file >> w >> h >> fl >> fs;
			m_window.create(sf::VideoMode(w, h), "Ultra Geometry Dash");
			m_window.setFramerateLimit(fl);
		}
		if (token == "Font") {
			std::string fontfile;
			int size;
			int r, g, b;
			file >> fontfile >> size >> r >> g >> b;
			m_font.loadFromFile(fontfile);
			m_scoreText.setFont(m_font);
			m_scoreText.setCharacterSize(size);
			m_scoreText.setFillColor(sf::Color(r, g, b));

			m_font.loadFromFile(fontfile);
			m_controlsText.setFont(m_font);
			m_controlsText.setCharacterSize(size);
			m_controlsText.setFillColor(sf::Color(r, g, b));

			m_font.loadFromFile(fontfile);
			m_pauseText.setFont(m_font);
			m_pauseText.setCharacterSize(size);
			m_pauseText.setFillColor(sf::Color(r, g, b));

			m_font.loadFromFile(fontfile);
			m_coolDownText.setFont(m_font);
			m_coolDownText.setCharacterSize(size);
			m_coolDownText.setFillColor(sf::Color(r, g, b));
			
		}

		if (token == "Player") {
			
			file >> m_playerConfig.SR >> m_playerConfig.CR >> m_playerConfig.S>> m_playerConfig.FR >> m_playerConfig.FG >> m_playerConfig.FB >> m_playerConfig.OR >> m_playerConfig.OG >> m_playerConfig.OB >> m_playerConfig.OT >> m_playerConfig.V;
			
		}
		if (token == "Enemy") {
			;
			file >> m_enemyConfig.SR >> m_enemyConfig.CR >> m_enemyConfig.SMIN >> m_enemyConfig.SMAX >> m_enemyConfig.OR >> m_enemyConfig.OG >> m_enemyConfig.OB >> m_enemyConfig.OT >> m_enemyConfig.VMIN >> m_enemyConfig.VMAX >> m_enemyConfig.L >> m_enemyConfig.SI ;
			
		}

		if (token == "Bullet") {
		
			file >> m_bulletConfig.SR >> m_bulletConfig.CR >> m_bulletConfig.S >> m_bulletConfig.FR >> m_bulletConfig.FG >> m_bulletConfig.FB >> m_bulletConfig.OR >> m_bulletConfig.OG >> m_bulletConfig.OB >> m_bulletConfig.OT >> m_bulletConfig.V >> m_bulletConfig.L ;

		}
		



	}
}

void Game::spawnPlayer() {
	auto player = m_entityManager.addEntity("Player");
	m_player = player;

	Vec2 centerpos(m_window.getSize().x / 2.f, m_window.getSize().y / 2.f);

	player->m_transform = std::make_shared<CTransform>(centerpos, Vec2(0.f, 0.f), 0.f);
	player->m_shape = std::make_shared<CShape>(m_playerConfig.SR, m_playerConfig.V, sf::Color(m_playerConfig.FR, m_playerConfig.FG, m_playerConfig.FB), sf::Color(m_playerConfig.OR, m_playerConfig.OG, m_playerConfig.OB), m_playerConfig.OT);
	player->m_collision = std::make_shared<CCollision>(m_playerConfig.CR);
	player->m_input = std::make_shared<CInput>(false, false, false, false, false);
	player->m_score = std::make_shared<CScore>();
}

void Game::sRender() {
	m_window.clear();
	for (auto& e : m_entityManager.getEntities()) {
		if (e->m_shape && e->m_transform) {
			e->m_shape->circle.setPosition(e->m_transform->pos.x, e->m_transform->pos.y);
			e->m_transform->angle += 1.0f;
			e->m_shape->circle.setRotation(e->m_transform->angle);
			m_window.draw(e->m_shape->circle);
			
		}
	}


	m_scoreText.setString("Score : " + std::to_string(m_player->m_score->score));
	m_scoreText.setPosition(10, 10);
	



	m_controlsText.setString("WASD: Move  |  LMB: Shoot  |  RMB: Unleash something crazy  |  P: Pause  |  ESC: Quit \nDestroy enemies to stack points  |  More sides = bigger score  |  Get hit and your score resets to 0");
	m_controlsText.setPosition(15.0f, m_window.getSize().y - 35.0f);
	m_controlsText.setCharacterSize(16);
	m_window.draw(m_scoreText);

	float m_remainingcooldown = m_specialCoolDown - (m_currentframe - m_lastSpecialFrame);
	if (m_remainingcooldown > 0) {
		m_coolDownText.setString("Wave : " + std::to_string(static_cast<int>(m_remainingcooldown / 60.0f)));
	}
	else {
		m_coolDownText.setString("Wave : Ready");
	}
	


	if (m_currentframe <= 360) {
		m_window.draw(m_controlsText);
	}

	m_pauseText.setString("PAUSED");
	m_pauseText.setOrigin((m_pauseText.getLocalBounds().left + m_pauseText.getLocalBounds().width) / 2, (m_pauseText.getLocalBounds().top + m_pauseText.getLocalBounds().height) / 2);
	m_pauseText.setPosition(m_window.getSize().x / 2, m_window.getSize().y / 2);
	m_pauseText.setCharacterSize(50);
	if (m_paused) {
		m_window.draw(m_pauseText);
	}
	m_coolDownText.setPosition(m_window.getSize().x - 180.0f, 35.0f);
	m_window.draw(m_coolDownText);
	m_window.display();
}

void Game::run() {
	while (m_isrunning) {
		m_entityManager.update();
		sInput();
		if (!m_paused) {
			sMovement();
			sLifespan();
			sEnemySpawn();
			sCollision();
		}
		
		sRender();
		m_currentframe++;
	}

}
void Game::setPause(bool pause) {
	m_paused = pause;
	
}

void Game::sInput() {
	sf::Event event;
	while (m_window.pollEvent(event)) {
		if (event.type == sf::Event::Closed) {
			m_isrunning = false;
			m_window.close();

		}
		if (event.type == sf::Event::KeyPressed) {
			if (event.key.code == sf::Keyboard::A) {
				m_player->m_input->left = true;
			}
			if (event.key.code == sf::Keyboard::D) {
				m_player->m_input->right = true;
			}
			if (event.key.code == sf::Keyboard::W) {
				m_player->m_input->up = true;
			}
			if (event.key.code == sf::Keyboard::S) {
				m_player->m_input->down = true;
			}
			if (event.key.code == sf::Keyboard::P) {
				setPause(!m_paused);
			}
			if (event.key.code == sf::Keyboard::Escape) {
				m_isrunning = false;
				m_window.close();
			}
			
		
			
		}
		if (event.type == sf::Event::KeyReleased ) {
			if (event.key.code == sf::Keyboard::A) {
				m_player->m_input->left = false;
			}
			if (event.key.code == sf::Keyboard::D) {
				m_player->m_input->right = false;
			}
			if (event.key.code == sf::Keyboard::W) {
				m_player->m_input->up = false;
			}
			if (event.key.code == sf::Keyboard::S) {
				m_player->m_input->down = false;
			}
			
		}
		if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
			spawnBullet(m_player, Vec2((float)event.mouseButton.x, (float)event.mouseButton.y));
		}
		if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
			if (!m_paused && m_currentframe - m_lastSpecialFrame >= m_specialCoolDown) {
				spawnSpecialAttack();
				m_lastSpecialFrame = m_currentframe;
			}
		}


	}


	}

void Game::sMovement()
{
	m_player->m_transform->velocity = Vec2(0.f, 0.f);
	
	if (m_player->m_input->up) {
		m_player->m_transform->velocity.y = -m_playerConfig.S;
	}
	if (m_player->m_input->down) {
		m_player->m_transform->velocity.y = m_playerConfig.S;
	}
	if (m_player->m_input->left) {
		m_player->m_transform->velocity.x = -m_playerConfig.S;
	}
	if (m_player->m_input->right) {
		m_player->m_transform->velocity.x = m_playerConfig.S;
	}
	for (auto& e : m_entityManager.getEntities()) {
		if (e->m_transform) {
			e->m_transform->pos += e->m_transform->velocity;
		}
	}
	if (m_player->m_transform->pos.x < 0.f) {
		m_player->m_transform->pos.x = 0.f;
	}
	if (m_player->m_transform->pos.y < 0.f) {
		m_player->m_transform->pos.y = 0.f;
	}
	if (m_player->m_transform->pos.x + m_player->m_shape->circle.getRadius() > m_window.getSize().x) {
		m_player->m_transform->pos.x = m_window.getSize().x - m_player->m_shape->circle.getRadius();
	}
	if (m_player->m_transform->pos.y + m_player->m_shape->circle.getRadius() > m_window.getSize().y) {
		m_player->m_transform->pos.y = m_window.getSize().y - m_player->m_shape->circle.getRadius();
	}
	if (m_player->m_transform->pos.x - m_playerConfig.CR < 0.0f) {
		m_player->m_transform->pos.x = m_playerConfig.CR;
	}
	if (m_player->m_transform->pos.y - m_playerConfig.CR < 0.0f) {
		m_player->m_transform->pos.y = m_playerConfig.CR;
	}

	for (auto& s : m_entityManager.getEntityMap("Special")) {
		if (s->m_transform->pos.x < -60.0f) {
			s->destroy();
		}
	}
}

void Game::spawnBullet(std::shared_ptr<Entity> entity, const Vec2& mousePos){
	Vec2 direction = mousePos - entity->m_transform->pos;
	direction.normalize();
	Vec2 velocity = direction * m_bulletConfig.S;
	auto bullet = m_entityManager.addEntity("Bullet");
	bullet->m_transform = std::make_shared<CTransform>(entity->m_transform->pos, velocity, 0.f);
	bullet->m_shape = std::make_shared<CShape>(m_bulletConfig.SR, m_bulletConfig.V, sf::Color(m_bulletConfig.FR, m_bulletConfig.FG, m_bulletConfig.FB), sf::Color(m_bulletConfig.OR, m_bulletConfig.OG, m_bulletConfig.OB), m_bulletConfig.OT);
	bullet->m_collision = std::make_shared<CCollision>(m_bulletConfig.CR);
	bullet->m_lifespan = std::make_shared<CLifespan>(m_bulletConfig.L);


}


void Game::sLifespan() {
	for (auto& e : m_entityManager.getEntities()) {
		if (e->m_lifespan) {
			e->m_lifespan->remainingtime--;
			if (e->m_lifespan->remainingtime <= 0) {
				e->destroy();
			}
			else if (e->m_shape) {
				float ratio = static_cast<float>(e->m_lifespan->remainingtime) /  static_cast<float>(e->m_lifespan->lifespan);
				sf::Color color = e->m_shape->circle.getFillColor();
				sf::Color outlinecolor = e->m_shape->circle.getOutlineColor();
				color.a = static_cast<sf::Uint8>(255 * ratio);
				e->m_shape->circle.setFillColor(color);
				outlinecolor.a = color.a;
				e->m_shape->circle.setOutlineColor(outlinecolor);
			}
		}


		
	}
}

void Game::sEnemySpawn() {
	if (m_currentframe - m_lastspawntime >= m_enemyConfig.SI) {
		spawnEnemy();
		m_lastspawntime = m_currentframe;
	}
}

void Game::spawnEnemy() {
	auto enemy = m_entityManager.addEntity("Enemy");
	int Xmin = m_enemyConfig.SR;
	int Xmax = m_window.getSize().x - m_enemyConfig.SR;
	int Ymin = m_enemyConfig.SR;
	int Ymax = m_window.getSize().y - m_enemyConfig.SR;
	float x = static_cast<float>(Xmin + (rand() % (1 + Xmax - Xmin)));
	float y = static_cast<float>(Ymin + (rand() % (1 + Ymax - Ymin)));

	float FR = static_cast<float>(rand() % 256);
	float FG = static_cast<float>(rand() % 256);
	float FB = static_cast<float>(rand() % 256);

	float speed = m_enemyConfig.SMIN + (static_cast<float>(rand()) / RAND_MAX) * (m_enemyConfig.SMAX - m_enemyConfig.SMIN);
	float angle = static_cast<float>(rand() % 360);
	Vec2 velocity(speed * std::cos(angle * 3.14159f / 180.f), speed* std::sin(angle * 3.14159f / 180.f));

	int randV = m_enemyConfig.VMIN + (rand() % (1 + m_enemyConfig.VMAX - m_enemyConfig.VMIN));
	

	enemy->m_transform = std::make_shared<CTransform>(Vec2(x, y), velocity, angle);
	enemy->m_shape = std::make_shared<CShape>(m_enemyConfig.SR, randV, sf::Color(FR,FG,FB), sf::Color(m_enemyConfig.OR, m_enemyConfig.OG, m_enemyConfig.OB), m_enemyConfig.OT);
	enemy->m_collision = std::make_shared<CCollision>(m_enemyConfig.CR);


}

void Game::sCollision() {
	for (auto& b : m_entityManager.getEntityMap("Bullet")) {
		for (auto& e : m_entityManager.getEntityMap("Enemy")) {
			float dist = b->m_transform->pos.dist(e->m_transform->pos);
			float totalrad = e->m_collision->radius + b->m_collision->radius;
			if (dist <= totalrad) {
				spawnsmallEnemy(e);
				e->destroy();
				b->destroy();
				m_player->m_score->score += e->m_shape->circle.getPointCount() * 100;
				
			}
			
		}
	}
	for (auto& enemy : m_entityManager.getEntityMap("Enemy")) {
		if (enemy->m_transform->pos.x + m_enemyConfig.SR >= m_window.getSize().x || enemy->m_transform->pos.x - m_enemyConfig.SR <= 0) {
			enemy ->m_transform->velocity.x = -enemy->m_transform->	velocity.x;
		}
		if (enemy->m_transform->pos.y + m_enemyConfig.SR >= m_window.getSize().y || enemy->m_transform->pos.y - m_enemyConfig.SR <= 0) {
			enemy->m_transform->velocity.y = -enemy->m_transform->velocity.y;
		}

	}
	for (auto& b : m_entityManager.getEntityMap("Player")) {
		for (auto& e : m_entityManager.getEntityMap("Enemy")) {
			float dist = b->m_transform->pos.dist(e->m_transform->pos);
			float totalrad = e->m_collision->radius + b->m_collision->radius;
			if (dist <= totalrad) {
				e->destroy();
				b->m_transform->pos = Vec2(m_window.getSize().x / 2 , m_window.getSize().y / 2 );
				m_player->m_score->score = 0;
			}

		}
	}

	for (auto& s : m_entityManager.getEntityMap("Special")) {
		if (!s->m_collision) { continue; }
		for (auto& e : m_entityManager.getEntityMap("Enemy")) {
			if (s->m_transform->pos.dist(e->m_transform->pos) <= (s->m_collision->radius + e->m_collision->radius)) {
				spawnsmallEnemy(e);
				e->destroy();
				m_player->m_score->score += e->m_shape->circle.getPointCount() * 100;
			}
		}
	}

}

void Game::spawnsmallEnemy(std::shared_ptr<Entity> enemy) {
	size_t vertices = enemy->m_shape->circle.getPointCount();

	float stepAngle = 360.0f / static_cast<float> (vertices);

	for (size_t t = 0; t < vertices; ++t) {
		auto small = m_entityManager.addEntity("SmallEnemy");

		float rad = (t * stepAngle) * 3.14 / 180.f;

		Vec2 vel(m_enemyConfig.SMIN * std::cos(rad), m_enemyConfig.SMAX * std::sin(rad));

		small->m_transform = std::make_shared<CTransform>(enemy->m_transform->pos, vel, 0.0f);
		small->m_shape = std::make_shared<CShape>(m_enemyConfig.SR / 2.0f, static_cast<int>(vertices), enemy->m_shape->circle.getFillColor(), enemy->m_shape->circle.getOutlineColor(), m_enemyConfig.OT);
		
		small->m_lifespan = std::make_shared<CLifespan>(m_enemyConfig.L);


	}

}
void Game::spawnSpecialAttack() {
	float radius = 30.0f;
	float spacingY = radius * 1.2f;
	float rows = static_cast<int>(m_window.getSize().y / spacingY) + 2;
	int trailCols = 5;
	int spacingX = radius * 1.1f;

	

	for (int i = 0;i < rows; i++) {
		for (int col = 0;col < trailCols;++col) {
			float TrailRatio = 1.0f - (static_cast<float>(col) / static_cast<float>(trailCols));
			sf::Uint8 alpha = static_cast<sf::Uint8>(220 * TrailRatio);
			auto star = m_entityManager.addEntity("Special");
			star->m_transform = std::make_shared<CTransform>(Vec2(m_window.getSize().x + radius+(col * spacingX), i * spacingY), Vec2(-8.0f, 0.0f), 0.0f);
			star->m_shape = std::make_shared<CShape>(radius, 4, sf::Color(0, 200, 255, alpha), sf::Color(255, 255, 255, alpha), 0.5f);
			if (col == 0) {
				star->m_collision = std::make_shared<CCollision>(radius);
			}
			

		}
	

	}
}