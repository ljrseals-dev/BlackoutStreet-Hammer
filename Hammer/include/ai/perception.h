#pragma once

namespace Hammer::AI {

struct Vector3 {
    float X = 0.f;
    float Y = 0.f;
    float Z = 0.f;
};

struct PerceptionData {
    float SightRadius = 2000.0f;
    float HearingRadius = 1500.0f;
    bool bCanSeeTarget = false;
    bool bCanHearTarget = false;

    void UpdatePerception(float DistanceToTarget, bool bIsTargetMakingNoise) {
        bCanSeeTarget = DistanceToTarget <= SightRadius;
        bCanHearTarget = bIsTargetMakingNoise && (DistanceToTarget <= HearingRadius);
    }
};

struct CoverPoint {
    Vector3 Location;
    float ThreatScore = 0.0f;   // lower is better
    bool bIsHighCover = false;
};

enum class EnemyArchetype {
    Rusher,
    Suppressor,
    Flanker
};

} // namespace Hammer::AI
