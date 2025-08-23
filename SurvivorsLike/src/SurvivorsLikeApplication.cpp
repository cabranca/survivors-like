#include <Cabrankengine.h>

#include <Cabrankengine/Core/EntryPoint.h>

#include "Level.h"
#include "PlayerSystem.h"
#include "AimSystem.h"
#include "BulletSystem.h"
#include "EnemySpawnSystem.h"
#include "EnemyAISystem.h"
#include "VelocitySystem.h"
#include "CameraSystem.h"
#include "CollisionSystem.h"
#include "ScoreSystem.h"
#include "RenderSystem.h"
#include "AudioSystem.h"

namespace survivors_like {

	class SurvivorsLike : public cabrankengine::Application {
	public:
		SurvivorsLike() {
			m_EntityManager = std::make_shared<cabrankengine::EntityManager>();

			pushLayer(new Level(m_EntityManager));
			pushLayer(new PlayerSystem(m_EntityManager));
			m_EntityManager->onUpdate(); // TODO: Maybe we could add another method to EntityManager to add an entity and update it immediately?
			pushLayer(new AimSystem(m_EntityManager));
			pushLayer(new BulletSystem(m_EntityManager));
			pushLayer(new EnemySpawnSystem(m_EntityManager));
			pushLayer(new EnemyAISystem(m_EntityManager));
			pushLayer(new VelocitySystem(m_EntityManager));
			pushLayer(new CameraSystem(m_EntityManager));
			pushLayer(new CollisionSystem(m_EntityManager));
			pushLayer(new ScoreSystem(m_EntityManager));
			pushLayer(new RenderSystem(m_EntityManager));

			// Initialize the audio system
			AudioSystem::init();
			AudioSystem::playSound(cabrankengine::CAudio2D("assets/sounds/breakout.mp3", true));
		}

		~SurvivorsLike() {};

	private:
		cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
	};

	bool isPaused = false;
}

cabrankengine::Application* cabrankengine::createApplication() {
	return new survivors_like::SurvivorsLike();
}
