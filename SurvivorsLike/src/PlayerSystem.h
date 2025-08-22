#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

	class PlayerSystem : public cabrankengine::Layer {
	public:
		PlayerSystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

		// Callback for when the layer must update
		virtual void onUpdate(cabrankengine::Timestep delta) override;

		// Callback in case the layer needs to render something using ImGui
		virtual void onImGuiRender() override;

	private:
		void resetPlayer();
		
		cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity; // Player entity to be controlled by this system
	};
}
