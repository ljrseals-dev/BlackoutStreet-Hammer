#pragma once

#include "movement/movement_spec.h"
#include <vector>

namespace Hammer::Tooling {

/** Offline parameter-sweep contract (Brute Genius / redesigned-fiesta). */
struct BruteGeniusSweep {
    std::vector<Specs::MovementParameters> CandidateSpace;

    float ScoreCandidate(const Specs::MovementParameters& /*Params*/,
                         const Specs::MovementMetrics& Metrics) const {
        // Lower time-to-max-speed and controlled stop distance are preferred.
        return (Metrics.TimeToMaxSpeed * 0.5f) + (Metrics.StopDistance * 0.2f);
    }
};

} // namespace Hammer::Tooling
