#pragma once

#include <string>
#include <vector>

namespace Hammer::Tooling {

/** Camera / shot planning contract (PXL Director / video-prompt specs only). */
struct CameraShotSpec {
    std::string ShotName;
    float FocalLength = 35.0f;
    float FStop = 2.8f;
    std::string Description;
};

struct PxlDirectorPlan {
    std::vector<CameraShotSpec> Shots;

    void AddIntroShot() {
        Shots.push_back({
            "Intro_Street_Approach",
            24.0f,
            2.0f,
            "Wide rainy street approach toward E. Seals Memorial Substation"
        });
    }

    void AddPowerCutShot() {
        Shots.push_back({
            "Event_PowerCut",
            50.0f,
            1.8f,
            "Dramatic cut to black; emergency lights flicker"
        });
    }
};

} // namespace Hammer::Tooling
