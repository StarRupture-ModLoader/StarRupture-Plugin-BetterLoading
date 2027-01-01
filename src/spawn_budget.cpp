#include "spawn_budget.h"
#include "plugin_helpers.h"
#include "loading_fields.h"
#include <MassSimulation_classes.hpp>

static SDK::UMassSimulationSettings* g_cdo = nullptr;

static double g_defaultSpawnSlice = 0.0;

bool EnsureBudgetCaptured()
{
    if (g_cdo)
        return true;

    // No row for the slice member on this game build: the feature is off.
    if (!SpawnSliceAvailable())
        return false;

    SDK::UMassSimulationSettings* cdo = SDK::UMassSimulationSettings::GetDefaultObj();
    if (!cdo)
    {
        LOG_DEBUG("Budget: UMassSimulationSettings CDO not reachable yet");
        return false;
    }

    const double* slice = SpawnSliceIn(cdo);
    if (!slice)
        return false;

    g_cdo               = cdo;
    g_defaultSpawnSlice = *slice;

    LOG_INFO("Budget: CDO at %p -- game value: spawn slice %.4f s",
             static_cast<void*>(cdo),
             g_defaultSpawnSlice);
    return true;
}

void ApplySpawnSlice(double seconds)
{
    double* slice = SpawnSliceIn(g_cdo);
    if (!slice || seconds <= 0.0)
        return;

    if (*slice == seconds)
        return;

    *slice = seconds;
    LOG_INFO("Budget: actor spawn time slice = %.2f ms (game default %.2f ms)",
             seconds * 1000.0, g_defaultSpawnSlice * 1000.0);
}

void RestoreBudgetDefaults()
{
    double* slice = SpawnSliceIn(g_cdo);
    if (!slice)
        return;

    if (*slice == g_defaultSpawnSlice)
        return;

    *slice = g_defaultSpawnSlice;
    LOG_DEBUG("Budget: spawn time slice restored to %.4f s", g_defaultSpawnSlice);
}

bool   IsBudgetCaptured()            { return g_cdo != nullptr; }
double GetSpawnSliceSeconds()        { const double* slice = SpawnSliceIn(g_cdo); return slice ? *slice : 0.0; }
double GetDefaultSpawnSliceSeconds() { return g_defaultSpawnSlice; }
