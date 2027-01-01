# Update notes

## Next

- **Game values come from the version object map.** BetterLoading reads the spawn time slice and the rail and belt budgets from the ModLoader's version object map (the "version map") for the running game build, instead of from numbers built into the DLL.
- **A missing game value no longer refuses the plugin.** If the version map has no row for your game build, only the part that needs it turns off (spawn time slice, rail and belt budget, or the per-frame cap removal) and the plugin stays loaded. `betterloading status` says "not available on this game build" for that part.
- **Loads on more ModLoaders.** It needs plugin interface 73 (ModLoader v1.23.0 or newer).
- **`betterloading status` is shorter.** It no longer prints the failed-spawn retry interval or the rail ramp times, which the plugin never changed.
