# BetterLoading

> **Deprecated.** StarRupture now covers what this plugin did, so it is no longer maintained and does not load on the current game build. The source stays here for reference.

A [StarRupture ModLoader](https://github.com/AlienXAXS/StarRupture-ModLoader) plugin that stops your base
trickling in one building at a time after a level load.

## The problem

Load a save with a large base and the buildings around you pop in over tens of seconds, long after the loading
screen has gone. The save is not still being read. The game spawns each building's actor on demand, paced by a
time budget, and after a load every visible building has to queue through it.

The game used to also allow only one building actor per frame. The game has since removed that cap, so there is
nothing left to lift, and this plugin no longer touches it.

## What this plugin does

**1. Raises the spawn time slice.** `UMassSimulationSettings::DesiredActorSpawningTimeSlicePerTick` ships at
0.0015 s (1.5 ms). The default here is 4 ms. The budget costs nothing while idle: the spawner breaks out
immediately when its request queue is empty, so a raised slice is only spent when something is waiting to spawn.

**2. Raises the rail and belt budget, which is a separate thing.** Spline-based buildings do not come through
Mass actor spawning at all. They are paced by
`UCrSplineBasedBuildingsSpawnerSubsystemSettings::TimeBudgetForSpawningSplineMeshComponentsPerFrame`, with its
own per-frame budget and its own maximum. That is why rails are the last thing to finish appearing after a load
no matter what the Mass slice is set to. The plugin scales it by 4x rather than setting a value, because the
shipped numbers are only discovered at runtime.

Both changes are reverted on plugin shutdown or reload.

## Why the spawn-in still is not a neat spiral

Mass *does* order spawn requests by distance. `GetNextRequestToSpawn` picks the lowest
`FMassActorSpawnRequest::Priority`, and `UMassRepresentationActorManagement::GetSpawnPriority` returns
`LODSignificance - (on screen ? 1.0 : 0.0)`, refreshed every tick for any request still queued.

But that ordering is **per queue**, and there is more than one queue. Each representation subsystem owns its
own spawner subsystem with its own request array and its own 1.5 ms budget:

| Representation subsystem | Spawner it uses |
|---|---|
| `UCrMassBuildingRepresentationSubsystem` | `UCrMassBuildingSpawnerSubsystem` |
| `UCrMassFoundableRepresentationSubsystem` | base `UMassActorSpawnerSubsystem` |
| `UCrLogisticsAgentRepresentationSubsystem` | `UCrMassActorSpawnerSubsystem` |
| `UCrMassRepresentationSubsystem`, enemies, crowd | base / `UMassCrowdSpawnerSubsystem` |
| spline-based buildings (rails, belts) | not Mass actor spawning at all |

Nothing orders *across* those queues. Several of them drain at once, each internally nearest-first, and the
result on screen is interleaved from several independent spatial orderings — plus rails on a different
mechanism entirely. That reads as "things appear all over the place", and it is expected rather than a bug in
the ordering.

## Configuration

`<game_dir>/Plugins/config/BetterLoading.ini`, generated on first run.

| Section | Key | Default | Meaning |
|---|---|---|---|
| `General` | `Enabled` | `true` | Master switch. |

That is the whole file, on purpose. Installing BetterLoading *is* the decision — a plugin that has to be tuned
before it does the thing it is named after has moved its own job onto the user. With `Enabled` on you get the
a 4 ms spawn budget and a 4x rail and belt budget, and there is nothing else to set.

The slice used to be a config entry with a slider. It was dropped because a value someone typed during one test
and left in an ini is a permanent, invisible frame-time cost with nothing on screen to explain it — the same
reason the loader refuses to persist per-plugin log levels. It survives as a **session-only** console override, which is where a debugging tool belongs: per-run, and visible in the thing
that caused it.

On client builds the config UI applies `Enabled` live, with no reload.

## Console

Registered in both console front-ends, which on a dedicated server is the only way to reach any of this.
Nothing here is saved; every override is gone on reload or restart.

```
betterloading                      # same as: betterloading status
betterloading slice 8              # spawn time slice, in milliseconds
betterloading slice default        # back to the plugin's 4 ms
betterloading rails 8              # scale the rail/belt spline-mesh budget
betterloading rails default        # back to the plugin's 4x
```

`status` prints the live vs. shipped spawn slice and the live vs. shipped rail/belt budget. A line reads "not available on this game build" when the loader has no row
for that part (see *Game values* below).

**The rail numbers are worth reading the first time you run this.** Nobody has seen the shipped values for
`TimeBudgetForSpawningSplineMeshComponentsPerFrame` yet — they are read off the CDO and written to
`modloader.log` at INFO on the first capture. That log line is what tells us whether 4x is sensible or wildly
off. The `Start`/`End` ramp fields are left alone: reading them as a ramp is unverified.

## If it misbehaves

`betterloading slice default` and `betterloading rails default` put the plugin's own values back, and turning
`Enabled` off restores the game's own values, without unloading anything. That is the first thing to try if
something looks wrong.

### What the plugin deliberately does not touch

`DesiredActorFailedSpawningRetryTimeInterval` ships at 5.0 s against stock Unreal's 0.5. The plugin neither reads
nor writes it: it only affects spawns that return `Failed`, which this spawner should not produce (it sets
`SpawnCollisionHandlingOverride = AlwaysSpawn`), and `UMassRepresentationSubsystem::Initialize` caches it per
world anyway, so writing it mid-session would do nothing until the next load.

## Game values

The game values this plugin needs come from the ModLoader's version object map (the "version map"), looked up
for the game build that is running, not from numbers built into the DLL. It needs plugin interface **73**
(ModLoader v1.23.0 or newer). Every value is optional: if the version map has no row for your game build, only
the part that needs it turns off and the plugin stays loaded.

| Part | Needs | Off when missing |
|---|---|---|
| Spawn time slice | `UMassSimulationSettings::DesiredActorSpawningTimeSlicePerTick` | slice stays the game's |
| Rail and belt budget | `UCrSplineBasedBuildingsSpawnerSubsystemSettings::TimeBudgetForSpawningSplineMeshComponentsPerFrame` and `::MaxTimeBudgetForSpawningSplineMeshComponents` | budget stays the game's |

## Requirements

- Visual Studio 2022 (MSVC v143, C++20)
- [StarRupture-Game-SDK](https://github.com/AlienXAXS/StarRupture-Game-SDK)
- [StarRupture-Plugin-SDK](https://github.com/AlienXAXS/StarRupture-Plugin-SDK) (interface v73)
- StarRupture with ModLoader installed

Both SDKs are consumed from **sibling checkouts**:

```
GitHub/
├── StarRupture-Game-SDK/
├── StarRupture-Plugin-SDK/
└── StarRupture-Plugin-BetterLoading/   <- this repo
```

Adjust [`Shared.props`](Shared.props) if your layout differs, or override with
`/p:GameSDKRoot=... /p:PluginSDKInclude=...`.

## Building

```bat
msbuild BetterLoading.sln /p:Configuration="Client Release" /p:Platform=x64
```

Output lands at `build/<Configuration>/Plugins/BetterLoading.dll`.

| Configuration | Target | Define |
|---|---|---|
| `Client Debug` / `Client Release` | Game client | `MODLOADER_CLIENT_BUILD` |
| `Server Debug` / `Server Release` | Dedicated server | `MODLOADER_SERVER_BUILD` |

## Layout

| Path | Role |
|---|---|
| [`src/plugin.cpp`](src/plugin.cpp) | `GetPluginInfo` / `OnPluginLoadHooks` / `PluginInit` / `PluginShutdown` |
| [`src/spawn_budget.cpp`](src/spawn_budget.cpp) | `UMassSimulationSettings` CDO knobs |
| [`src/spline_budget.cpp`](src/spline_budget.cpp) | `UCrSplineBasedBuildingsSpawnerSubsystemSettings` — the rail/belt budget |
| [`src/loading_apply.cpp`](src/loading_apply.cpp) | Single place that turns config into applied state |
| [`src/loading_config.cpp`](src/loading_config.cpp) | Config schema and typed accessors |
| [`src/loading_console.cpp`](src/loading_console.cpp) | The `betterloading` command |
