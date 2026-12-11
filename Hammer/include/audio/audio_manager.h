#pragma once

#include "director/hammer_director.h"
#include <string>

namespace Hammer::Audio {

struct AudioCue {
    std::string CueName;
    float VolumeMultiplier = 1.0f;
};

class AudioManager {
public:
    AudioCue GetAmbientCue(Director::HammerPhase Phase) const {
        if (Phase == Director::HammerPhase::PowerCut) {
            return {"PowerCut_Sweep", 1.0f};
        }
        if (Phase == Director::HammerPhase::DarkPhase) {
            return {"Rain_Bed_Muffled", 0.9f};
        }
        return {"Rain_Bed", 0.8f};
    }
};

} // namespace Hammer::Audio
