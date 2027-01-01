#include "loading_fields.h"
#include "plugin_helpers.h"
#include <plugin_interface.h>
#include <MassSimulation_classes.hpp>
#include <Chimera_classes.hpp>
#include <iterator>
#include "plugin_map.h"

// The game members this plugin writes, resolved by the loader for the running
// game build, once, in OnPluginLoadHooks.
static auto s_spawnSlice   = SR_FIELD(decltype(SDK::UMassSimulationSettings::DesiredActorSpawningTimeSlicePerTick),
                                      UMassSimulationSettings, DesiredActorSpawningTimeSlicePerTick, 0);
static auto s_splinePerFrame = SR_FIELD(decltype(SDK::UCrSplineBasedBuildingsSpawnerSubsystemSettings::TimeBudgetForSpawningSplineMeshComponentsPerFrame),
                                        UCrSplineBasedBuildingsSpawnerSubsystemSettings, TimeBudgetForSpawningSplineMeshComponentsPerFrame, 0);
static auto s_splineMax      = SR_FIELD(decltype(SDK::UCrSplineBasedBuildingsSpawnerSubsystemSettings::MaxTimeBudgetForSpawningSplineMeshComponents),
                                        UCrSplineBasedBuildingsSpawnerSubsystemSettings, MaxTimeBudgetForSpawningSplineMeshComponents, 0);

// The site key is the hookName spawn_gate.cpp scans under, without the plugin
// prefix the loader adds.
const char* const kSpawnGateKey = "UCrMassBuildingSpawnerSubsystem::SpawnActor (per-frame gate)";

static PluginMap::Feature s_spawnSliceFeature{ "spawn-slice", "Spawn time slice",
    { "UMassSimulationSettings::DesiredActorSpawningTimeSlicePerTick" }, {} };
static PluginMap::Feature s_splineFeature{ "spline-budget", "Rail and belt budget",
    { "UCrSplineBasedBuildingsSpawnerSubsystemSettings::TimeBudgetForSpawningSplineMeshComponentsPerFrame",
      "UCrSplineBasedBuildingsSpawnerSubsystemSettings::MaxTimeBudgetForSpawningSplineMeshComponents" }, {} };
static PluginMap::Feature s_gateFeature{ "spawn-gate", "Per-frame spawn cap removal",
    { kSpawnGateKey }, {} };

#if defined(PLUGIN_DEV_ROW_FALLBACK)
// Dev builds only: values read from the game builds' own exes and PDBs
// (129402, 130045, 131596) and from the Game SDK dumps (127004), used only for
// a build the loader has no row for. Taken out once the version map carries
// the rows. 128786 has no measurement and so no entry.
static const PluginFieldCandidate kSpawnSliceRows[] = {
    { 127004, 0x28, 8, 0, nullptr },
    { 129402, 0x28, 8, 0, nullptr },
    { 130045, 0x28, 8, 0, nullptr },
    { 131596, 0x28, 8, 0, nullptr },
};
static const PluginFieldCandidate kSplinePerFrameRows[] = {
    { 127004, 0x38, 4, 0, nullptr },
    { 129402, 0x38, 4, 0, nullptr },
    { 130045, 0x38, 4, 0, nullptr },
    { 131596, 0x38, 4, 0, nullptr },
};
static const PluginFieldCandidate kSplineMaxRows[] = {
    { 127004, 0x44, 4, 0, nullptr },
    { 129402, 0x44, 4, 0, nullptr },
    { 130045, 0x44, 4, 0, nullptr },
    { 131596, 0x44, 4, 0, nullptr },
};
#endif

void ResolveLoadingFields(IPluginSelf* self, IPluginHookScanner* scanner)
{
    if (!self || !scanner)
        return;

    // Before the resolves, so a miss lands on the feature and not on the plugin.
    PluginMap::DeclareFeatures(scanner, self, s_spawnSliceFeature, s_splineFeature, s_gateFeature);

#if defined(PLUGIN_DEV_ROW_FALLBACK)
    PluginMap::ResolveField(scanner, self, s_spawnSlice,
        kSpawnSliceRows, static_cast<uint32_t>(std::size(kSpawnSliceRows)));
    PluginMap::ResolveField(scanner, self, s_splinePerFrame,
        kSplinePerFrameRows, static_cast<uint32_t>(std::size(kSplinePerFrameRows)));
    PluginMap::ResolveField(scanner, self, s_splineMax,
        kSplineMaxRows, static_cast<uint32_t>(std::size(kSplineMaxRows)));
#else
    PluginMap::ResolveFields(scanner, self, s_spawnSlice, s_splinePerFrame, s_splineMax);
#endif
}

bool SpawnGateAvailable()     { return s_gateFeature.On(); }
bool SpawnSliceAvailable()    { return s_spawnSliceFeature.On(); }
bool SplineBudgetAvailable()  { return s_splineFeature.On(); }

double* SpawnSliceIn(void* settings)  { return s_spawnSliceFeature.On() ? s_spawnSlice.In(settings) : nullptr; }
float*  SplinePerFrameIn(void* settings) { return s_splineFeature.On() ? s_splinePerFrame.In(settings) : nullptr; }
float*  SplineMaxIn(void* settings)      { return s_splineFeature.On() ? s_splineMax.In(settings) : nullptr; }
