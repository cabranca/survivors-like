#include "ScoreSystem.h"

#include <imgui.h>
#include <Cabrankengine/Core/Application.h>
#include <Cabrankengine/Core/Input.h>
#include <Cabrankengine/Core/Logger.h>
#include <Cabrankengine/Core/Window.h>
#include "AudioSystem.h"

using namespace cabrankengine;

namespace survivors_like {

	extern bool isPaused;

	ScoreSystem::ScoreSystem(const Ref<EntityManager>& entityManager)
		: Layer("ScoreSystem"), m_EntityManager(entityManager) {
		CE_INFO("Creating Score System");

		auto windowWidth = Application::get().getWindow().getWidth();
		CText textComponent(nullptr, 48.f, glm::vec2(windowWidth / 2.f - 150.f, 10.f), glm::u8vec4(255));
		ImGuiIO& io = ImGui::GetIO();
		textComponent.font = io.Fonts->AddFontFromFileTTF("assets/OpenSans-Regular.ttf", 20.0f);
		
		m_ScoreLabel = m_EntityManager->addEntity();
		m_ScoreLabel->addComponent<CText>(textComponent);
		m_ScoreLabel->addComponent<CScore>();
		
		CE_INFO("Score System created");
	}

	void ScoreSystem::onUpdate(cabrankengine::Timestep delta) {
		if (isPaused) return;

		if (Input::isKeyPressed(Key::R)) {
			clearScore();
			return;
        }

		auto& scoreComponent = m_ScoreLabel->getComponent<CScore>();
		for (const auto& entity : m_EntityManager->getEntities()) {
			if (entity->hasComponent<CEnemy>() && !entity->isActive()) {
				scoreComponent.value++;
				if (entity->hasComponent<CAudio2D>()) {
					auto& audioComponent = entity->getComponent<CAudio2D>();
					AudioSystem::playSound2D(audioComponent, entity->getComponent<CTransform>().position);
					entity->removeComponent<CAudio2D>();
				}
			}
		}
	}

	void ScoreSystem::onImGuiRender() {
		
		auto& scoreComponent = m_ScoreLabel->getComponent<CScore>();
		auto& scoreText = m_ScoreLabel->getComponent<CText>();
		std::string scoreStr = std::string("Score: ") + std::to_string(scoreComponent.value);
		ImVec2 pos = ImGui::GetWindowPos();
		ImGui::GetForegroundDrawList()->AddText(
			scoreText.font, scoreText.size, ImVec2(pos.x + scoreText.position.x, pos.y + scoreText.position.y),
			IM_COL32(scoreText.color.r, scoreText.color.g, scoreText.color.b, scoreText.color.a), scoreStr.c_str());
	}

	void ScoreSystem::clearScore() {
		m_ScoreLabel->getComponent<CScore>().value = 0;
	}
}
