// Emits the Hammer contract values as deterministic JSON.
// The committed copy lives at <repo>/contracts/blackout_contracts.json and is
// checked against this output by CTest (contracts_in_sync) and CI.
#include <iostream>
#include <sstream>
#include <string>

#include "core/character_attributes.h"
#include "weapons/weapon_spec.h"
#include "movement/movement_spec.h"
#include "ai/perception.h"
#include "director/hammer_director.h"
#include "director/director_timing.h"
#include "director/ue_phase_map.h"
#include "world/substation_spec.h"
#include "audio/audio_manager.h"

using namespace Hammer;

static std::string Esc(const std::string& In) {
    std::string Out;
    for (char C : In) {
        switch (C) {
            case '"':  Out += "\\\""; break;
            case '\\': Out += "\\\\"; break;
            case '\n': Out += "\\n";  break;
            default:   Out += C;
        }
    }
    return Out;
}
static std::string Q(const std::string& S) { return "\"" + Esc(S) + "\""; }
static std::string N(float V) { std::ostringstream O; O << V; return O.str(); }

int main() {
    const Core::CharacterAttributes Attr;
    const Specs::WeaponSpecification Weapon;
    const Specs::MovementParameters Move;
    const AI::PerceptionData Perception;
    const Director::DirectorTiming Timing;
    const World::SubstationData Substation;
    const Audio::AudioManager Audio;
    Director::HammerDirector Dir;

    const Director::HammerPhase Phases[] = {
        Director::HammerPhase::Approach, Director::HammerPhase::ActiveFight,
        Director::HammerPhase::PowerCut, Director::HammerPhase::DarkPhase,
        Director::HammerPhase::Resolved };
    const size_t Count = sizeof(Phases) / sizeof(Phases[0]);

    std::ostringstream J;
    J << "{\n";
    J << "  \"contract_version\": \"1.0.0\",\n";
    J << "  \"generated_by\": \"Hammer/tools/export_contracts.cpp\",\n";

    J << "  \"tribute\": {\n";
    J << "    \"weapon_name\": " << Q(Weapon.Name) << ",\n";
    J << "    \"weapon_description\": " << Q(Weapon.Description) << ",\n";
    J << "    \"substation_name\": " << Q(Substation.LocationName) << ",\n";
    J << "    \"objective_tag\": " << Q(Substation.ObjectiveTag) << ",\n";
    J << "    \"dispatcher\": {\n";
    for (size_t I = 0; I < Count; ++I) {
        Dir.SetPhase(Phases[I]);
        J << "      " << Q(Director::ToHammerPhaseName(Phases[I])) << ": "
          << Q(Dir.GetDispatcherMessage()) << (I + 1 < Count ? "," : "") << "\n";
    }
    J << "    }\n  },\n";

    J << "  \"attributes\": {\n";
    J << "    \"max_health\": " << N(Attr.MaxHealth) << ",\n";
    J << "    \"max_stamina\": " << N(Attr.MaxStamina) << "\n  },\n";

    J << "  \"weapon\": {\n";
    J << "    \"clip_size\": " << Weapon.ClipSize << ",\n";
    J << "    \"max_ammo\": " << Weapon.MaxAmmo << ",\n";
    J << "    \"starting_reserve\": " << Weapon.StartingReserve() << ",\n";
    J << "    \"recoil_pitch\": " << N(Weapon.RecoilPitch) << ",\n";
    J << "    \"recoil_yaw\": " << N(Weapon.RecoilYaw) << "\n  },\n";

    J << "  \"movement\": {\n";
    J << "    \"max_walk_speed\": " << N(Move.MaxWalkSpeed) << ",\n";
    J << "    \"ground_acceleration\": " << N(Move.GroundAcceleration) << ",\n";
    J << "    \"ground_friction\": " << N(Move.GroundFriction) << ",\n";
    J << "    \"air_control\": " << N(Move.AirControl) << ",\n";
    J << "    \"jump_z_velocity\": " << N(Move.JumpZVelocity) << ",\n";
    J << "    \"hammer_only_max_sprint_speed\": " << N(Move.MaxSprintSpeed) << "\n  },\n";

    J << "  \"perception\": {\n";
    J << "    \"sight_radius\": " << N(Perception.SightRadius) << ",\n";
    J << "    \"hearing_radius\": " << N(Perception.HearingRadius) << "\n  },\n";

    J << "  \"director\": {\n";
    J << "    \"ue_phase_map\": {\n";
    for (size_t I = 0; I < Count; ++I) {
        J << "      " << Q(Director::ToHammerPhaseName(Phases[I])) << ": "
          << Q(Director::ToUEPhaseName(Phases[I])) << (I + 1 < Count ? "," : "") << "\n";
    }
    J << "    },\n";
    J << "    \"timing_seconds\": {\n";
    J << "      \"PreFight\": " << N(Timing.PreFightSeconds) << ",\n";
    J << "      \"PowerCut\": " << N(Timing.PowerCutSeconds) << ",\n";
    J << "      \"DarkPhase\": " << N(Timing.DarkPhaseSeconds) << "\n    }\n  },\n";

    J << "  \"audio\": {\n";
    for (size_t I = 0; I < Count; ++I) {
        const Audio::AudioCue Cue = Audio.GetAmbientCue(Phases[I]);
        J << "    " << Q(Director::ToHammerPhaseName(Phases[I])) << ": { \"cue\": "
          << Q(Cue.CueName) << ", \"volume\": " << N(Cue.VolumeMultiplier) << " }"
          << (I + 1 < Count ? "," : "") << "\n";
    }
    J << "  }\n}\n";

    std::cout << J.str();
    return 0;
}
