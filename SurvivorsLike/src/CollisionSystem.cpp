#include "CollisionSystem.h"

#include <Cabrankengine/Core/CollisionSolver.h>
#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;

namespace survivors_like {

	CollisionSystem::CollisionSystem(const Ref<EntityManager>& entityManager)
		: Layer("CollisionSystem"), m_EntityManager(entityManager) {
		CE_INFO("Creating Collision System");
		for (const auto& entity : m_EntityManager->getEntities()) {
			if (entity->hasComponent<CPlayer>()) {
				CE_ASSERT(entity->hasComponent<CCollisionBox>(), "Player entity must have a CCollisionBox component.");
				m_PlayerEntity = entity;
				break;
			}
		}
		CE_INFO("Collision System created");
	}

	/*
		Se me ocurrieron al menos dos formas de hacer colisiones:
		La que dejo implementada es la más legible (para mí) y la más rápida, O(n + n^2 / 4) .
		Sin embargo, requiere de memoria adicional para almacenar enemigos y balas.
		La otra forma sería agregar masks a los componentes de colisión y recorrer
		todas las entidades en un for anidado verificando si las máscaras son compatibles
		y luego chequeando la colisión. Esto me da complejidad O(n^2) y no es tan legible,
		pero no requiere de memoria adicional. Además, si se usan máscaras, se pueden
		agregar más tipos de colisiones sin necesidad de agregar más componentes.
		Es decir, podríamos capaz prescindir de components que funcionen como tags.
		Sería algo más parecido a un sistema de colisiones por capas que podría quedar
		implementado en el engine.
	*/
	void CollisionSystem::onUpdate(Timestep delta) {
        if (!m_PlayerEntity->isActive()) return;
		
		std::vector<Ref<Entity>> enemies;
		std::vector<Ref<Entity>> bullets;

		for (const auto& entity : m_EntityManager->getEntities()) {
			if (!entity->isActive() || !entity->hasComponent<CCollisionBox>()) continue;

			if (entity->hasComponent<CEnemy>()) {
				enemies.push_back(entity);
			}

			if (entity->hasComponent<CBullet>()) {
				bullets.push_back(entity);
			}
		}

		for (const auto& enemy : enemies) {
			for (const auto& bullet : bullets) {
				if (isColliding(enemy, bullet)) {
					enemy->destroy();
				}
			}
			if (isColliding(enemy, m_PlayerEntity)) {
				m_PlayerEntity->destroy(); // TODO: Handle player death
			}
		}
	}

	bool CollisionSystem::isColliding(cabrankengine::EntPtr e1, cabrankengine::EntPtr e2) {
		const auto& e1Transform = e1->getComponent<CTransform>();
		const auto& e1CollisionBox = e1->getComponent<CCollisionBox>();
		const auto& e2Transform = e2->getComponent<CTransform>();
		const auto& e2CollisionBox = e2->getComponent<CCollisionBox>();
		
		return CollisionSolver::AABBCollision(
			e1Transform.position, e1CollisionBox,
			e2Transform.position, e2CollisionBox
		);
	}
}
