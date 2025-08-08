#include "ScoreSystem.h"

#include <Cabrankengine/Core/Logger.h>
#include <imgui/imgui.h>

using namespace cabrankengine;

namespace survivors_like {

	ScoreSystem::ScoreSystem(const std::shared_ptr<EntityManager>& entityManager)
		: Layer("ScoreSystem"), m_EntityManager(entityManager), m_Score(0), m_Font(nullptr) {
		CE_INFO("Creating Score System");

		ImGuiIO io = ImGui::GetIO();
		m_Font = io.Fonts->AddFontFromFileTTF("assets/OpenSans-Regular.ttf", 120.0f);

		CE_INFO("Score System created");
	}

	void ScoreSystem::onUpdate(cabrankengine::Timestep delta) {
		for (const auto& entity : m_EntityManager->getEntities()) {
			if (entity->hasComponent<CEnemy>() && !entity->isActive()) {
				m_Score++;
			}
		}
	}

	void ScoreSystem::onImGuiRender() {
		std::string scoreStr = std::string("Score: ") + std::to_string(m_Score);
		ImGui::GetForegroundDrawList()->AddText(m_Font, 48.0f, ImGui::GetWindowPos(), 0xffffffff, scoreStr.c_str());
	}
}
