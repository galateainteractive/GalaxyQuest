#include <atomic>

#include "port/port.h"

namespace {

struct StageEntry {
    const char* name;
    const char* label;
    int scenarios;
};

// Scenario counts come from each stage's ScenarioData.bcsv in RMGE01.
// Story/menu-only stages are deliberately omitted; every entry here can be
// entered as gameplay through requestChangeStageInGameMoving.
const StageEntry kStages[] = {
    {"HeavensDoorGalaxy", "Gateway Galaxy", 2},
    {"EggStarGalaxy", "Good Egg Galaxy", 6},
    {"HoneyBeeKingdomGalaxy", "Honeyhive Galaxy", 6},
    {"StarDustGalaxy", "Space Junk Galaxy", 6},
    {"BattleShipGalaxy", "Battlerock Galaxy", 7},
    {"HeavenlyBeachGalaxy", "Beach Bowl Galaxy", 6},
    {"PhantomGalaxy", "Ghostly Galaxy", 6},
    {"CosmosGardenGalaxy", "Gusty Garden Galaxy", 6},
    {"IceVolcanoGalaxy", "Freezeflame Galaxy", 6},
    {"SandClockGalaxy", "Dusty Dune Galaxy", 7},
    {"OceanRingGalaxy", "Sea Slide Galaxy", 6},
    {"HellProminenceGalaxy", "Melty Molten Galaxy", 6},
    {"FactoryGalaxy", "Toy Time Galaxy", 6},
    {"CannonFleetGalaxy", "Dreadnought Galaxy", 6},
    {"OceanPhantomCaveGalaxy", "Ocean Phantom Cave", 6},
    {"ReverseKingdomGalaxy", "Gold Leaf Galaxy", 6},
    {"OceanFloaterLandGalaxy", "Buoy Base Galaxy", 2},
    {"KoopaBattleVs1Galaxy", "Bowser Battle 1", 1},
    {"KoopaBattleVs2Galaxy", "Bowser Battle 2", 1},
    {"KoopaBattleVs3Galaxy", "Bowser Battle 3", 1},
    {"KoopaJrShipLv1Galaxy", "Bowser Jr. Airship", 1},
    {"TriLegLv1Galaxy", "Megaleg", 1},
    {"FloaterOtaKingGalaxy", "Kingfin", 1},
    {"SkullSharkGalaxy", "Bonefin", 1},
    {"SurfingLv1Galaxy", "Loopdeeloop Galaxy", 1},
    {"SurfingLv2Galaxy", "Loopdeeswoop Galaxy", 1},
    {"TamakoroExLv1Galaxy", "Rolling Green Galaxy", 1},
    {"TamakoroExLv2Galaxy", "Rolling Gizmo Galaxy", 1},
    {"CubeBubbleExLv1Galaxy", "Bubble Breeze Galaxy", 1},
    {"CubeBubbleExLv2Galaxy", "Bubble Blast Galaxy", 1},
    {"BeltConveyerExGalaxy", "Sweet Sweet Galaxy", 1},
    {"FlipPanelExGalaxy", "Flipswitch Galaxy", 1},
    {"BreakDownPlanetGalaxy", "Hurry-Scurry Galaxy", 1},
    {"HoneyBeeExGalaxy", "Honeyclimb Galaxy", 1},
    {"CocoonExGalaxy", "Sling Pod Galaxy", 1},
    {"TransformationExGalaxy", "Boo's Boneyard", 1},
    {"TeresaMario2DGalaxy", "Matter Splatter Galaxy", 1},
    {"DarkRoomGalaxy", "Dark Room Galaxy", 1},
    {"FishTunnelGalaxy", "Bigmouth Galaxy", 1},
    {"TearDropGalaxy", "Drip Drop Galaxy", 1},
    {"SnowCapsuleGalaxy", "Snow Cap Galaxy", 1},
    {"AstroGalaxy", "Comet Observatory", 5},
    {"LibraryRoom", "Library", 1},
    {"PeachCastleGardenGalaxy", "Castle Garden", 1},
    {"PeachCastleFinalGalaxy", "Castle Finale", 1},
};

std::atomic<int> sPending{0};

int clampIndex(int index) {
    const int count = (int)(sizeof(kStages) / sizeof(kStages[0]));
    return index < 0 ? 0 : index >= count ? count - 1 : index;
}

}  // namespace

extern "C" int port_stage_count(void) { return (int)(sizeof(kStages) / sizeof(kStages[0])); }
extern "C" const char* port_stage_name(int index) { return kStages[clampIndex(index)].name; }
extern "C" const char* port_stage_label(int index) { return kStages[clampIndex(index)].label; }
extern "C" int port_stage_scenario_count(int index) { return kStages[clampIndex(index)].scenarios; }

extern "C" void port_stage_request(int index, int scenario) {
    index = clampIndex(index);
    int count = kStages[index].scenarios;
    scenario = scenario < 1 ? 1 : scenario > count ? count : scenario;
    // Zero means no request, so both packed fields are stored one-based.
    sPending.store(((scenario & 0xFF) << 8) | ((index + 1) & 0xFF));
}

extern "C" int port_stage_request_pending(void) { return sPending.load() != 0; }

extern "C" int port_stage_take_request(int* index, int* scenario) {
    int request = sPending.exchange(0);
    if (!request) return 0;
    if (index) *index = (request & 0xFF) - 1;
    if (scenario) *scenario = (request >> 8) & 0xFF;
    return 1;
}
