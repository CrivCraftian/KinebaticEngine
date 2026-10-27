#include <ECS/ECS.h>

namespace KBT {
    entt::entity ECS::CreateEntity(entt::registry& reg)
    {
        entt::entity e = reg.create();
        return e;
    }
}
