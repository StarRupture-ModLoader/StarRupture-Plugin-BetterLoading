#include "spline_budget.h"
#include "plugin_helpers.h"
#include "loading_fields.h"
#include <Chimera_classes.hpp>

static SDK::UCrSplineBasedBuildingsSpawnerSubsystemSettings* g_cdo = nullptr;

static float g_defaultPerFrame = 0.0f;
static float g_defaultMax      = 0.0f;

bool EnsureSplineBudgetCaptured()
{
    if (g_cdo)
        return true;

    // No row for one of the two budget members on this game build: the feature
    // is off.
    if (!SplineBudgetAvailable())
        return false;

    SDK::UCrSplineBasedBuildingsSpawnerSubsystemSettings* cdo =
        SDK::UCrSplineBasedBuildingsSpawnerSubsystemSettings::GetDefaultObj();

    if (!cdo)
    {
        LOG_DEBUG("Spline: CrSplineBasedBuildingsSpawnerSubsystemSettings CDO not reachable yet");
        return false;
    }

    const float* perFrame = SplinePerFrameIn(cdo);
    const float* maxBudget = SplineMaxIn(cdo);
    if (!perFrame || !maxBudget)
        return false;

    g_cdo             = cdo;
    g_defaultPerFrame = *perFrame;
    g_defaultMax      = *maxBudget;

    // Logged at INFO on purpose: nobody has seen these numbers yet, and one line
    // in a real run is what tells us whether the multiplier below is sensible.
    LOG_INFO("Spline: CDO at %p -- game values: perFrame=%.6f max=%.6f",
             static_cast<void*>(cdo),
             g_defaultPerFrame,
             g_defaultMax);
    return true;
}

void ApplySplineBudget(float multiplier)
{
    float* perFrameAt = SplinePerFrameIn(g_cdo);
    float* maxAt      = SplineMaxIn(g_cdo);
    if (!perFrameAt || !maxAt || multiplier <= 0.0f)
        return;

    const float perFrame = g_defaultPerFrame * multiplier;
    const float maxBudget = g_defaultMax * multiplier;

    if (*perFrameAt == perFrame && *maxAt == maxBudget)
        return;

    *perFrameAt = perFrame;
    *maxAt      = maxBudget;

    LOG_INFO("Spline: rail/belt budget x%.2f -- perFrame %.6f -> %.6f, max %.6f -> %.6f",
             multiplier, g_defaultPerFrame, perFrame, g_defaultMax, maxBudget);
}

void RestoreSplineBudgetDefaults()
{
    float* perFrameAt = SplinePerFrameIn(g_cdo);
    float* maxAt      = SplineMaxIn(g_cdo);
    if (!perFrameAt || !maxAt)
        return;

    if (*perFrameAt == g_defaultPerFrame && *maxAt == g_defaultMax)
        return;

    *perFrameAt = g_defaultPerFrame;
    *maxAt      = g_defaultMax;

    LOG_DEBUG("Spline: rail/belt budget restored (perFrame=%.6f max=%.6f)",
              g_defaultPerFrame, g_defaultMax);
}

bool IsSplineBudgetCaptured() { return g_cdo != nullptr; }

float GetSplinePerFrameBudget() { const float* at = SplinePerFrameIn(g_cdo); return at ? *at : 0.0f; }
float GetSplineMaxBudget()      { const float* at = SplineMaxIn(g_cdo);      return at ? *at : 0.0f; }

float GetDefaultSplinePerFrameBudget() { return g_defaultPerFrame; }
float GetDefaultSplineMaxBudget()      { return g_defaultMax; }
