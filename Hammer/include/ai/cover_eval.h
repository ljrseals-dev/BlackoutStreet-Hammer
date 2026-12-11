#pragma once

#include "ai/perception.h"
#include <vector>
#include <algorithm>

namespace Hammer::AI {

/** Simple cover evaluation contract (EQS-style scoring abstraction). */
struct CoverEvaluator {
    std::vector<CoverPoint> Candidates;

    /** Returns the cover point with the lowest ThreatScore, or nullptr if empty. */
    const CoverPoint* SelectBestCover() const {
        if (Candidates.empty()) {
            return nullptr;
        }
        return &*std::min_element(Candidates.begin(), Candidates.end(),
            [](const CoverPoint& A, const CoverPoint& B) {
                return A.ThreatScore < B.ThreatScore;
            });
    }
};

} // namespace Hammer::AI
