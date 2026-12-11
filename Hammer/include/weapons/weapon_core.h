#pragma once

#include "weapons/weapon_spec.h"

namespace Hammer::Specs {

class WeaponCore {
private:
    WeaponSpecification Spec;
    int CurrentClip;
    int ReserveAmmo;

public:
    explicit WeaponCore(WeaponSpecification spec = WeaponSpecification());

    bool Fire();
    bool Reload();

    int GetClip() const { return CurrentClip; }
    int GetReserve() const { return ReserveAmmo; }
    const WeaponSpecification& GetSpec() const { return Spec; }
};

} // namespace Hammer::Specs
