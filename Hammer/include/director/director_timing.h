#pragma once

namespace Hammer::Director {

/** Default phase durations in seconds. Mirrors ABlackoutDirector timing UPROPERTYs. */
struct DirectorTiming {
    float PreFightSeconds  = 30.0f;
    float PowerCutSeconds  = 4.0f;    // dramatic cut + emergency lights
    float DarkPhaseSeconds = 120.0f;
};

} // namespace Hammer::Director
