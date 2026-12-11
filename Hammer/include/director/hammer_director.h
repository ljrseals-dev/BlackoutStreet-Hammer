#pragma once

#include <string>

namespace Hammer::Director {

enum class HammerPhase {
    Approach,
    ActiveFight,
    PowerCut,
    DarkPhase,
    Resolved
};

/**
 * Authoritative event timeline (headless contract).
 * Tribute: dispatcher messages reference the E. Seals Memorial Substation.
 */
class HammerDirector {
private:
    HammerPhase CurrentPhase = HammerPhase::Approach;

public:
    void SetPhase(HammerPhase NewPhase) { CurrentPhase = NewPhase; }
    HammerPhase GetPhase() const { return CurrentPhase; }

    std::string GetDispatcherMessage() const {
        switch (CurrentPhase) {
            case HammerPhase::Approach:
                return "All units, approaching the E. Seals Memorial Substation. Grid unstable.";
            case HammerPhase::ActiveFight:
                return "Contacts engaged near the substation. Hold the line.";
            case HammerPhase::PowerCut:
                return "Warning: Power grid failure. Switching to emergency backups.";
            case HammerPhase::DarkPhase:
                return "Grid is dark. Secure the substation panel. Watch your corners.";
            case HammerPhase::Resolved:
                return "Substation secured. Seals would be proud.";
            default:
                return "";
        }
    }
};

} // namespace Hammer::Director
