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

	void AudioSystem::playSound(const char* soundFile, bool loop) {
		s_SoundEngine->play2D(soundFile, loop);
	}
}