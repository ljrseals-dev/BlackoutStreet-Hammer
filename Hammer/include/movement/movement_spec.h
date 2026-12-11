#pragma once

namespace Hammer::Specs {

/**
 * Parameters inspired by Project Borealis PBCharacterMovement philosophy.
 *
 * Fields marked [shared] are mirrored on UE5 ABlackoutCharacter and are
 * enforced by tools/check_parity.py. MaxSprintSpeed is Hammer-only until the
 * UE5 side gains a sprint ability (Phase 2).
 */
struct MovementParameters {
    float MaxWalkSpeed = 420.0f;        // [shared]
    float MaxSprintSpeed = 900.0f;      // Hammer-only (see note above)
    float GroundAcceleration = 2048.0f; // [shared] -> MaxAcceleration
    float GroundFriction = 8.0f;        // [shared]
    float AirControl = 0.35f;           // [shared]
    float JumpZVelocity = 350.0f;       // [shared]
};

/** Metrics used by Brute Genius scoring. */
struct MovementMetrics {
    float TimeToMaxSpeed = 0.0f;
    float AirStrafeGain = 0.0f;
    float StopDistance = 0.0f;
};

} // namespace Hammer::Specs
