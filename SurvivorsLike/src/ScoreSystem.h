#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

class ImFont;

namespace survivors_like {

	class ScoreSystem : public cabrankengine::Layer {
		public:
			ScoreSystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);
			void onUpdate(cabrankengine::Timestep delta) override;
			void onImGuiRender() override;

		private:
			std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
			int m_Score;
			ImFont* m_Font;
	};
}
