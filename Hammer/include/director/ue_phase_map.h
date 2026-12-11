#pragma once

#include "director/hammer_director.h"

namespace Hammer::Director {

/**
 * Maps Hammer's five narrative phases onto the four EBlackoutPhase values
 * used by the UE5 ABlackoutDirector (PreFight, PowerCut, DarkPhase, Resolve).
 * Approach and ActiveFight both live inside UE's PreFight; the UE side
 * distinguishes them with a "contacts engaged" flag (see docs/PARITY.md).
 */
constexpr const char* ToUEPhaseName(HammerPhase Phase) {
    switch (Phase) {
        case HammerPhase::Approach:    return "PreFight";
        case HammerPhase::ActiveFight: return "PreFight";
        case HammerPhase::PowerCut:    return "PowerCut";
        case HammerPhase::DarkPhase:   return "DarkPhase";
        case HammerPhase::Resolved:    return "Resolve";
    }
    return "";
}

constexpr const char* ToHammerPhaseName(HammerPhase Phase) {
    switch (Phase) {
        case HammerPhase::Approach:    return "Approach";
        case HammerPhase::ActiveFight: return "ActiveFight";
        case HammerPhase::PowerCut:    return "PowerCut";
        case HammerPhase::DarkPhase:   return "DarkPhase";
        case HammerPhase::Resolved:    return "Resolved";
    }
    return "";
}

} // namespace Hammer::Director
