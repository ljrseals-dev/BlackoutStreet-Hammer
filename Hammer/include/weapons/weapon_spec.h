#pragma once

#include <string>
#include <algorithm>

namespace Hammer::Specs {

// Earnest Seals tribute
constexpr const char* TRIBUTE_WEAPON_NAME = "Seals-9 Service Rifle";
constexpr const char* TRIBUTE_WEAPON_DESC = "Standard issue. Named in honor of Officer E. Seals.";

struct WeaponSpecification {
    std::string Name = TRIBUTE_WEAPON_NAME;
    std::string Description = TRIBUTE_WEAPON_DESC;
    int MaxAmmo = 120;
    int ClipSize = 30;
    float RecoilPitch = 0.5f;
    float RecoilYaw = 0.2f;

    /** Reserve ammo at spawn: total capacity minus the loaded clip. */
    int StartingReserve() const { return MaxAmmo - ClipSize; }
};

} // namespace Hammer::Specs
