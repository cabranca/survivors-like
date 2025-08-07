#include <Cabrankengine/Core/CollisionSolver.h>

namespace cabrankengine {

	bool CollisionSolver::AABBCollision(const glm::vec3& pos1, const CCollisionBox& b1, const glm::vec3& pos2, const CCollisionBox& b2)
	{
		auto& half1 = b1.halfSize;
		auto& half2 = b2.halfSize;

		auto deltax = std::abs(pos1.x - pos2.x);
		auto deltay = std::abs(pos1.y - pos2.y);
		auto deltaz = std::abs(pos1.z - pos2.z);

		auto overlapx = half1.x + half2.x - deltax;
		auto overlapy = half1.y + half2.y - deltay;
		auto overlapz = half1.z + half2.z - deltaz;

		return (overlapx > 0 && overlapy > 0 && overlapz > 0);
	}
}
