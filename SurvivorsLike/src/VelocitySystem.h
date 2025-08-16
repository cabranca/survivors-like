#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

    class VelocitySystem : public cabrankengine::Layer {
        public:
            VelocitySystem(const cabrankengine::Ref<cabrankengine::EntityManager>& entityManager);

            virtual void onUpdate(cabrankengine::Timestep delta) override;
        
        private:            
            cabrankengine::Ref<cabrankengine::EntityManager> m_EntityManager;
            cabrankengine::Ref<cabrankengine::Entity> m_PlayerEntity;
    };
}
