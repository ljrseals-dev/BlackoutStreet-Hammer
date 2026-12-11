#include "weapons/weapon_core.h"

namespace Hammer::Specs {

WeaponCore::WeaponCore(WeaponSpecification spec)
    : Spec(std::move(spec))
    , CurrentClip(Spec.ClipSize)
    , ReserveAmmo(Spec.MaxAmmo - Spec.ClipSize)
{
}

bool WeaponCore::Fire() {
    if (CurrentClip > 0) {
        CurrentClip--;
        return true;
    }
    return false;
}

bool WeaponCore::Reload() {
    if (ReserveAmmo <= 0 || CurrentClip == Spec.ClipSize) {
        return false;
    }

    const int Needed = Spec.ClipSize - CurrentClip;
    const int ToLoad = std::min(Needed, ReserveAmmo);

    CurrentClip += ToLoad;
    ReserveAmmo -= ToLoad;
    return true;
}

} // namespace Hammer::Specs
