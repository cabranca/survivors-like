#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class ScoreSystem : public cabrankengine::Layer {
		public:
			ScoreSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);
			void onUpdate(cabrankengine::Timestep delta) override;
			void onImGuiRender() override;

		private:
			void clearScore();

			cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
			cabrankengine::Ref<cabrankengine::Entity> m_ScoreLabel;
	};
}
