#pragma once

#include <vector>
#include <Cabrankengine/Core/Core.h>
#include <Cabrankengine/ECS/Entity.h>

namespace cabrankengine
{
	using EntPtr = Ref<Entity>; // For now the idea is that the entities are shared between m_Entities and m_EntitiesToAdd.
	using Entities = std::vector<EntPtr>;

	class EntityManager
	{
	public:
		EntityManager();

		// Update the entities states.
		void onUpdate();

		// Create the entity and return it to the caller.
		EntPtr addEntity();

		// Return all entities.
		const Entities& getEntities() const;

		// Return first instance of an entity with the required component, or nullptr if not found
		template <typename T>
		const EntPtr getEntityWithComponent() {
			for (auto& entity : m_Entities) {
				if (entity->hasComponent<T>()) {
					return entity;
				}
			}
			return nullptr;
		}

	private:
		Entities m_Entities; // All the current entities.
		Entities m_EntitiesToAdd; // Entities to be added in the next Entity Manager Update.
		size_t m_TotalEntities; // Total amount of entities since the game started.
	};
}

