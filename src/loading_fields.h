#pragma once

#include <cstdint>

struct IPluginSelf;
struct IPluginHookScanner;

// The game members and the code site this plugin needs, asked of the loader's
// version object map (its "version map"). Each feature is off, and only that
// feature, when the loader has no row for one of its keys on the running game
// build; the plugin still loads.

// Declare the features and resolve their members. Callable only from
// OnPluginLoadHooks.
void ResolveLoadingFields(IPluginSelf* self, IPluginHookScanner* scanner);

// The per-frame spawn gate patch. Its site is resolved in spawn_gate.cpp.
extern const char* const kSpawnGateKey;
bool SpawnGateAvailable();

// Mass spawn time slice (UMassSimulationSettings).
bool    SpawnSliceAvailable();
double* SpawnSliceIn(void* settings); // null when the member did not resolve

// Rail and belt budgets (UCrSplineBasedBuildingsSpawnerSubsystemSettings).
bool   SplineBudgetAvailable();
float* SplinePerFrameIn(void* settings);
float* SplineMaxIn(void* settings);
