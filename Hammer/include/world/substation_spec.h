#pragma once

#include <string>

namespace Hammer::World {

/** Contract for the primary objective location (Earnest Seals tribute). */
struct SubstationData {
    std::string LocationName = "E. Seals Memorial Substation";
    std::string ObjectiveTag = "Beale Substation 02";   // matches concept art UI
    bool bIsPowered = true;
    bool bRequiresNightVisionToInspect = false;

    void ApplyPowerCut() {
        bIsPowered = false;
        bRequiresNightVisionToInspect = true;
    }

    void RestorePower() {
        bIsPowered = true;
        bRequiresNightVisionToInspect = false;
    }
};

} // namespace Hammer::World
