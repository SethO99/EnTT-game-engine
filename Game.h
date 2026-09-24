#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include <random>
#include <fstream>
#include <vector>
#include <entt/entt.hpp>
#include "Components.h"
#include "InputSystem.h"
#include "Systems/MovementSystem.h"
#include "Systems/RenderSystem.h"





class Game {
public:
    Game() : m_window(sf::VideoMode({ 1280, 720 }), "Geometry Dodger DOD", sf::Style::Close) {
        m_window.setFramerateLimit(60);
        std::ifstream file("highscore.txt");
        if (file.is_open()) file >> m_highScore;
        spawnPlayer();
    }

    void run() {
        while (m_window.isOpen()) {
            float dt = m_deltaClock.restart().asSeconds();
            processEvents();
            if (!m_isGameOver) update(dt);
            render();
        }
    }

private:
    void spawnPlayer() {
        m_player = m_registry.create();
        m_registry.emplace<PlayerTag>(m_player);
        m_registry.emplace<CTransform>(m_player, sf::Vector2f(640.f, 360.f), sf::Vector2f(0.f, 0.f));
        m_registry.emplace<CCircleCollider>(m_player, 16.0f);
        // Explicit unsigned cast '3u' prevents narrowing conversion errors
        m_registry.emplace<CShapeRender>(m_player, 3u, 16.0f, sf::Color(46, 204, 113));
    }

    void spawnBullet(sf::Vector2f target) {
        auto& pTrans = m_registry.get<CTransform>(m_player);
        sf::Vector2f dir = target - pTrans.position;
        float len = std::hypot(dir.x, dir.y);
        if (len == 0.f) return;
        dir /= len;

        entt::entity bullet = m_registry.create();
        m_registry.emplace<BulletTag>(bullet);
        m_registry.emplace<CTransform>(bullet, pTrans.position, dir * 550.0f);
        m_registry.emplace<CCircleCollider>(bullet, 5.0f);
        // Explicit unsigned cast '8u' prevents narrowing conversion errors
        m_registry.emplace<CShapeRender>(bullet, 8u, 5.0f, sf::Color::Yellow);
        m_registry.emplace<CLifetime>(bullet, 1.8f);
    }

    void spawnEnemy() {
        static std::mt19937 rng(1337);
        std::uniform_real_distribution<float> distSide(0.f, 4.f);
        std::uniform_real_distribution<float> distX(0.f, 1280.f);
        std::uniform_real_distribution<float> distY(0.f, 720.f);
        std::uniform_int_distribution<size_t> distPoints(3, 8);

        sf::Vector2f pos;
        int side = static_cast<int>(distSide(rng));
        if (side == 0)      pos = { distX(rng), -20.f };
        else if (side == 1) pos = { 1300.f, distY(rng) };
        else if (side == 2) pos = { distX(rng), 740.f };
        else                pos = { -20.f, distY(rng) };

        sf::Vector2f center(640.f, 360.f);
        sf::Vector2f dir = center - pos;
        float len = std::hypot(dir.x, dir.y);
        dir = (len != 0.f) ? (dir / len) : sf::Vector2f(0.f, 0.f);

        entt::entity enemy = m_registry.create();
        m_registry.emplace<EnemyTag>(enemy);
        m_registry.emplace<CTransform>(enemy, pos, dir * 120.0f);
        m_registry.emplace<CCircleCollider>(enemy, 15.0f);
        m_registry.emplace<CShapeRender>(enemy, distPoints(rng), 15.0f, sf::Color(231, 76, 60));
    }

    void processEvents() {
        sf::Event event;
        while (m_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) m_window.close();
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && !m_isGameOver) {
                spawnBullet(sf::Vector2f(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)));
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R && m_isGameOver) {
                reset();
            }
        }
    }

    void update(float dt) {
        // Run our extracted InputSystem
        InputSystem inputSys;
        inputSys.update(m_registry);

        // Movement System: Stream using EnTT views
        auto transView = m_registry.view<CTransform>();

        /*
        for (auto entity : transView) {
            auto& trans = transView.get<CTransform>(entity);
            trans.position += trans.velocity * dt;
        }*/
        MovementSystem moveSys;
        moveSys.update(m_registry, dt);

        RenderSystem renderSystem;
        renderSystem.update(m_registry, m_window);

        // Enemy Spawner Clock
        m_enemyTimer += dt;
        if (m_enemyTimer >= 0.8f) {
            spawnEnemy();
            m_enemyTimer = 0.0f;
        }

        // Lifetime System
        std::vector<entt::entity> toDestroy;
        auto lifeView = m_registry.view<CLifetime>();
        for (auto e : lifeView) {
            auto& life = lifeView.get<CLifetime>(e);
            life.remaining -= dt;
            if (life.remaining <= 0.0f) toDestroy.push_back(e);
        }

        // Collision System
        auto colView = m_registry.view<CCircleCollider, CTransform>();
        std::vector<entt::entity> colEntities(colView.begin(), colView.end());
        for (size_t i = 0; i < colEntities.size(); ++i) {
            for (size_t j = i + 1; j < colEntities.size(); ++j) {
                entt::entity e1 = colEntities[i];
                entt::entity e2 = colEntities[j];

                auto& t1 = colView.get<CTransform>(e1);
                auto& t2 = colView.get<CTransform>(e2);
                float rSum = colView.get<CCircleCollider>(e1).radius + colView.get<CCircleCollider>(e2).radius;
                float dx = t1.position.x - t2.position.x;
                float dy = t1.position.y - t2.position.y;

                if ((dx * dx + dy * dy) <= (rSum * rSum)) {
                    if ((m_registry.any_of<BulletTag>(e1) && m_registry.any_of<EnemyTag>(e2)) ||
                        (m_registry.any_of<EnemyTag>(e1) && m_registry.any_of<BulletTag>(e2))) {
                        toDestroy.push_back(e1);
                        toDestroy.push_back(e2);
                        m_score += 100;
                    }
                    if ((m_registry.any_of<PlayerTag>(e1) && m_registry.any_of<EnemyTag>(e2)) ||
                        (m_registry.any_of<EnemyTag>(e1) && m_registry.any_of<PlayerTag>(e2))) {
                        m_isGameOver = true;
                    }
                }
            }
        }

        for (entt::entity e : toDestroy) {
            if (m_registry.valid(e)) m_registry.destroy(e);
        }
    }

    void render() {
        m_window.clear(sf::Color(15, 18, 22));

        auto renderView = m_registry.view<CShapeRender, CTransform>();
        for (auto e : renderView) {
            const auto& renderData = renderView.get<CShapeRender>(e);
            const auto& transform = renderView.get<CTransform>(e);

            sf::CircleShape shape(renderData.radius, renderData.pointCount);
            shape.setOrigin(renderData.radius, renderData.radius);
            shape.setPosition(transform.position);
            shape.setFillColor(renderData.fillColor);
            m_window.draw(shape);
        }

        m_window.display();
    }

    void reset() {
        if (m_score > m_highScore) {
            m_highScore = m_score;
            std::ofstream file("highscore.txt");
            if (file.is_open()) file << m_highScore;
        }
        m_score = 0;
        m_isGameOver = false;
        m_registry.clear();
        spawnPlayer();
    }

    sf::RenderWindow m_window;
    entt::registry   m_registry;
    sf::Clock        m_deltaClock;
    entt::entity     m_player = entt::null;
    float            m_enemyTimer = 0.0f;
    int              m_score = 0;
    int              m_highScore = 0;
    bool             m_isGameOver = false;
};