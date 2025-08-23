#include "BulletSystem.h"

#include <Cabrankengine/Core/Input.h>
#include <Cabrankengine/Core/Logger.h>
#include "AudioSystem.h"

using namespace cabrankengine;

static int bulletSpawnerCounter = 0;

namespace survivors_like {

    extern bool isPaused;

    BulletSystem::BulletSystem(const Ref<EntityManager>& entityManager)
    : Layer("BulletSystem"), m_EntityManager(entityManager){
        CE_INFO("Creating BulletSystem");

        m_PlayerEntity = m_EntityManager->getEntityWithComponent<CPlayer>();
        CE_ASSERT(m_PlayerEntity, "Player entity not found.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CTransform>(), "Player entity must have a transform component.");
        CE_ASSERT(m_PlayerEntity->hasComponent<CMouseAim>(), "Player entity must have a mouse aim component.");

        CE_INFO("BulletSystem created");
    };

    void BulletSystem::onUpdate(Timestep delta) {
        if (Input::isKeyPressed(Key::R)) {
            clearAllBullets();
            return;
        }

        if (isPaused || !m_PlayerEntity->isActive()) return;

        clearDistantBullets();

        bulletSpawnerCounter++;
		if (bulletSpawnerCounter % 30 == 0) spawnBullet();

    };

    void BulletSystem::clearAllBullets() {
        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (entity->hasComponent<CBullet>()) {
                entity->destroy();
            }
        }
    }

    void BulletSystem::clearDistantBullets() {
        for (const EntPtr& entity : m_EntityManager->getEntities()) {
            if (!entity->hasComponent<CBullet>()) continue;

            if (glm::distance(entity->getComponent<CTransform>().position, m_PlayerEntity->getComponent<CTransform>().position) > 1000.0f) {
                entity->destroy();
            }
        }
    }

    void BulletSystem::spawnBullet() {
        const glm::vec3 playerPosition = m_PlayerEntity->getComponent<CTransform>().position;
        const glm::vec3 aimPosition = glm::vec3(m_PlayerEntity->getComponent<CMouseAim>().aimPosition, 0.f);

        auto bullet = m_EntityManager->addEntity();
        bullet->addComponent<CBullet>();
        bullet->addComponent<CTransform>(playerPosition, glm::vec3(), glm::vec3(10.f));
        bullet->addComponent<CLinearVelocity>(glm::vec3(glm::normalize(aimPosition - playerPosition)), 150.f);
        bullet->addComponent<CCollisionBox>(glm::vec3(10.f));
        bullet->addComponent<CColor>(glm::vec4(1.f, 1.f, 1.0f, 1.f));
        bullet->addComponent<CAudio2D>("assets/sounds/laserfire01.ogg");
        AudioSystem::playSound(bullet->getComponent<CAudio2D>());
    };
}
