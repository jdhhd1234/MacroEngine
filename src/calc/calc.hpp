#pragma once
#include "entt/entity/fwd.hpp"
#include <entt/entt.hpp>

using WorldRegistry = entt::registry;

class ArmyLogic
{
public:
    void Attack();
    void Defend();
    void Heal();
};