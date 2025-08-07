#pragma once

#include <Cabrankengine/Core/Layer.h>
#include <Cabrankengine/ECS/EntityManager.h>

namespace survivors_like {

    class VelocitySystem : public cabrankengine::Layer {
        public:
            VelocitySystem(const std::shared_ptr<cabrankengine::EntityManager>& entityManager);

            virtual void onUpdate(cabrankengine::Timestep delta) override;
        
        private:            
            std::shared_ptr<cabrankengine::EntityManager> m_EntityManager;
    };
}
