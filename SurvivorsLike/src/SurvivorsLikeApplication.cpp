#include <Cabrankengine.h>

namespace survivors_like {

	class SurvivorsLike : public cabrankengine::Application {
	public:
		SurvivorsLike() {

		}
		~SurvivorsLike() {

		}
	};
}

cabrankengine::Application* cabrankengine::CreateApplication() {
	return new survivors_like::SurvivorsLike();
}
