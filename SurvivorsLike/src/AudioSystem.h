#pragma once

#include <Cabrankengine/Core/Core.h>
#include <irrKlang.h>
#include <Cabrankengine/ECS/Components.hpp>

namespace survivors_like {

	class AudioSystem {
		public:
			static void init();

			static void playSound(const cabrankengine::CAudio2D& cAudio2D);

			static void playSound2D(const cabrankengine::CAudio2D& cAudio2D, const glm::vec3& position);

	private:
		inline static irrklang::ISoundEngine* s_SoundEngine = nullptr;
	};
}
