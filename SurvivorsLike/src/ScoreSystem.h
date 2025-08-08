#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class ScoreSystem : public cabrankengine::Layer {
		public:
			ScoreSystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);
			void onUpdate(cabrankengine::Timestep delta) override;
			void onImGuiRender() override;

		private:
			std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
			std::shared_ptr<cabrankengine::Entity> m_ScoreLabel;
	};
}
