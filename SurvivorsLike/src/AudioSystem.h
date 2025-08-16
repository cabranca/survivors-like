#pragma once

#include <Cabrankengine/Core/Core.h>
#include <irrKlang.h>

namespace survivors_like {

	class AudioSystem {
		public:
			static void init();

			static void playSound(const char* soundFile, bool loop);

	private:
		inline static irrklang::ISoundEngine* s_SoundEngine = nullptr;
	};
}
