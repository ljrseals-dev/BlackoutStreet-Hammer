#pragma once

#include <algorithm>

namespace Hammer::Core {

struct CharacterAttributes {
    float MaxHealth = 100.0f;
    float CurrentHealth = 100.0f;
    float MaxStamina = 100.0f;
    float CurrentStamina = 100.0f;

    void ApplyDamage(float Amount) {
        CurrentHealth = std::max(0.0f, CurrentHealth - Amount);
    }

    bool IsAlive() const { return CurrentHealth > 0.0f; }
};

} // namespace Hammer::Core
