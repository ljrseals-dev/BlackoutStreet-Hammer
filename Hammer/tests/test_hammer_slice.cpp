// Self-contained test runner (no external test framework required).
#include <iostream>
#include <string>
#include <cstdlib>

#include "core/character_attributes.h"
#include "weapons/weapon_core.h"
#include "ai/perception.h"
#include "ai/cover_eval.h"
#include "director/hammer_director.h"
#include "world/substation_spec.h"
#include "audio/audio_manager.h"
#include "tooling/brute_genius.h"
#include "tooling/pxl_director.h"
#include "director/director_timing.h"
#include "director/ue_phase_map.h"
#include "movement/movement_spec.h"
#include <cstring>

using namespace Hammer;

static int g_failed = 0;
static int g_passed = 0;

#define CHECK(cond) do { \
    if (!(cond)) { \
        std::cerr << "  FAIL: " << #cond << "  (" << __FILE__ << ":" << __LINE__ << ")\n"; \
        ++g_failed; \
    } else { \
        ++g_passed; \
    } \
} while (0)

#define SECTION(name) std::cout << "[TEST] " << name << "\n"

int main() {
    std::cout << "Hammer - self-contained verification\n\n";

    SECTION("Phase 1: Core Attributes & Damage");
    {
        Core::CharacterAttributes Health;
        Health.ApplyDamage(30.0f);
        CHECK(Health.CurrentHealth == 70.0f);
        Health.ApplyDamage(100.0f);
        CHECK(Health.CurrentHealth == 0.0f);
        CHECK(Health.IsAlive() == false);
    }

    SECTION("Bonus: Tribute Weapon & Reload (Seals-9)");
    {
        Specs::WeaponCore Seals9;
        CHECK(Seals9.GetSpec().Name == "Seals-9 Service Rifle");
        CHECK(Seals9.GetSpec().Description == "Standard issue. Named in honor of Officer E. Seals.");

        for (int i = 0; i < 30; ++i) {
            CHECK(Seals9.Fire() == true);
        }
        CHECK(Seals9.GetClip() == 0);
        CHECK(Seals9.Fire() == false);

        CHECK(Seals9.Reload() == true);
        CHECK(Seals9.GetClip() == 30);
        CHECK(Seals9.GetReserve() == 60);
    }

    SECTION("Phase 3: AI Perception & Cover");
    {
        AI::PerceptionData Perception;
        Perception.UpdatePerception(1800.0f, false);
        CHECK(Perception.bCanSeeTarget == true);

        Perception.UpdatePerception(2200.0f, true);
        CHECK(Perception.bCanSeeTarget == false);
        CHECK(Perception.bCanHearTarget == false);

        Perception.UpdatePerception(1400.0f, true);
        CHECK(Perception.bCanHearTarget == true);

        AI::CoverEvaluator Eval;
        Eval.Candidates.push_back({{10.f, 0.f, 0.f}, 5.0f, true});
        Eval.Candidates.push_back({{20.f, 0.f, 0.f}, 1.0f, false});
        const AI::CoverPoint* Best = Eval.SelectBestCover();
        CHECK(Best != nullptr);
        CHECK(Best->ThreatScore == 1.0f);
    }

    SECTION("Phase 5 & 6: Director, Substation & Audio");
    {
        Director::HammerDirector Director;
        Audio::AudioManager AudioSystem;
        World::SubstationData Substation;

        CHECK(Director.GetPhase() == Director::HammerPhase::Approach);
        CHECK(Director.GetDispatcherMessage().find("E. Seals Memorial Substation") != std::string::npos);
        CHECK(Substation.LocationName == "E. Seals Memorial Substation");
        CHECK(Substation.bIsPowered == true);

        Director.SetPhase(Director::HammerPhase::PowerCut);
        Substation.ApplyPowerCut();
        auto Cue = AudioSystem.GetAmbientCue(Director.GetPhase());
        CHECK(Cue.CueName == "PowerCut_Sweep");
        CHECK(Substation.bIsPowered == false);
        CHECK(Substation.bRequiresNightVisionToInspect == true);

        Director.SetPhase(Director::HammerPhase::Resolved);
        Substation.RestorePower();
        CHECK(Director.GetDispatcherMessage().find("Seals would be proud") != std::string::npos);
        CHECK(Substation.bIsPowered == true);
    }

    SECTION("Phase 2: Brute Genius Sweep Contract");
    {
        Tooling::BruteGeniusSweep Sweep;
        Specs::MovementParameters Params;
        Params.MaxWalkSpeed = 600.0f;
        Specs::MovementMetrics Metrics;
        Metrics.TimeToMaxSpeed = 0.3f;
        Metrics.StopDistance = 50.0f;
        float Score = Sweep.ScoreCandidate(Params, Metrics);
        CHECK(Score > 0.0f);
    }

    SECTION("Phase 7: PXL Director Shot Plan");
    {
        Tooling::PxlDirectorPlan Plan;
        Plan.AddIntroShot();
        Plan.AddPowerCutShot();
        CHECK(Plan.Shots.size() == 2);
        CHECK(Plan.Shots[0].ShotName == "Intro_Street_Approach");
        CHECK(Plan.Shots[1].Description.find("emergency lights") != std::string::npos);
    }

    SECTION("Contracts: UE5 phase map, timing, shared values");
    {
        using Director::HammerPhase;
        CHECK(std::strcmp(Director::ToUEPhaseName(HammerPhase::Approach), "PreFight") == 0);
        CHECK(std::strcmp(Director::ToUEPhaseName(HammerPhase::ActiveFight), "PreFight") == 0);
        CHECK(std::strcmp(Director::ToUEPhaseName(HammerPhase::PowerCut), "PowerCut") == 0);
        CHECK(std::strcmp(Director::ToUEPhaseName(HammerPhase::DarkPhase), "DarkPhase") == 0);
        CHECK(std::strcmp(Director::ToUEPhaseName(HammerPhase::Resolved), "Resolve") == 0);

        Director::DirectorTiming Timing;
        CHECK(Timing.PreFightSeconds == 30.0f);
        CHECK(Timing.PowerCutSeconds == 4.0f);
        CHECK(Timing.DarkPhaseSeconds == 120.0f);

        Specs::WeaponSpecification Spec;
        CHECK(Spec.StartingReserve() == 90);
        Specs::WeaponCore Core(Spec);
        CHECK(Core.GetReserve() == Spec.StartingReserve());

        Specs::MovementParameters Move;
        CHECK(Move.MaxWalkSpeed == 420.0f);
        CHECK(Move.JumpZVelocity == 350.0f);
        CHECK(Move.AirControl == 0.35f);

        // Every phase has a distinct, non-empty dispatcher line.
        Director::HammerDirector Dir;
        const HammerPhase All[] = { HammerPhase::Approach, HammerPhase::ActiveFight,
            HammerPhase::PowerCut, HammerPhase::DarkPhase, HammerPhase::Resolved };
        for (int i = 0; i < 5; ++i) {
            Dir.SetPhase(All[i]);
            CHECK(!Dir.GetDispatcherMessage().empty());
            for (int j = i + 1; j < 5; ++j) {
                Director::HammerDirector Other;
                Other.SetPhase(All[j]);
                CHECK(Dir.GetDispatcherMessage() != Other.GetDispatcherMessage());
            }
        }
    }

    std::cout << "\n----------------------------------------\n";
    std::cout << "Passed: " << g_passed << "   Failed: " << g_failed << "\n";
    if (g_failed == 0) {
        std::cout << "ALL TESTS PASSED\n";
        return 0;
    }
    std::cout << "SOME TESTS FAILED\n";
    return 1;
}
