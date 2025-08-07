#include <Cabrankengine.h>

#include "Level.h"
#include "PlayerSystem.h"
#include "EnemyAISystem.h"
#include "VelocitySystem.h"
#include "RenderSystem.h"

namespace survivors_like {

	class SurvivorsLike : public cabrankengine::Application {
	public:
		SurvivorsLike() {
			m_EntityManager = std::make_shared<cabrankengine::EntityManager>();

			pushLayer(new Level(m_EntityManager));
			pushLayer(new PlayerSystem(m_EntityManager));
			m_EntityManager->onUpdate();
			pushLayer(new EnemyAISystem(m_EntityManager));
			pushLayer(new VelocitySystem(m_EntityManager));
			pushLayer(new RenderSystem(m_EntityManager));

			
		}
		~SurvivorsLike() {

		}

	private:
		std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
	};
}

cabrankengine::Application* cabrankengine::CreateApplication() {
	return new survivors_like::SurvivorsLike();
}
