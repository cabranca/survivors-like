#pragma once

#include <Cabrankengine/ECS/Entity.h>

namespace cabrankengine
{
	class CollisionSolver {
		public:
			static bool AABBCollision(const glm::vec3& pos1, const CCollisionBox& b1, const glm::vec3& pos2, const CCollisionBox& b2);
	};
}
