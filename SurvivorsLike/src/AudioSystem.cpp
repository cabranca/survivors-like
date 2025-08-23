#include "AudioSystem.h"

#include <Cabrankengine/Core/Logger.h>

using namespace cabrankengine;

namespace survivors_like {

	void AudioSystem::init() {
		s_SoundEngine = irrklang::createIrrKlangDevice();
		if (!s_SoundEngine) {
			CE_CORE_ERROR("Could not initialize the sound engine!");
		} else {
			CE_CORE_INFO("Sound engine initialized successfully.");
		}
	}

	void AudioSystem::playSound(const CAudio2D& cAudio2D) {
		s_SoundEngine->play2D(cAudio2D.filePath.data(), cAudio2D.looped);
	}

	void AudioSystem::playSound2D(const CAudio2D& cAudio2D, const glm::vec3& position) {
		auto sound = s_SoundEngine->play2D(cAudio2D.filePath.data(), cAudio2D.looped, false, true);
		if (!sound) 
			return;
		sound->setPosition(irrklang::vec3d<float>(position.x, position.y, position.z));
	}
}