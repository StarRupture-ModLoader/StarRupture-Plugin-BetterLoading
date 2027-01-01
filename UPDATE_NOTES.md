# Update notes

## Next

- **Game values come from the version object map.** BetterLoading reads the spawn time slice and the rail and belt budgets from the ModLoader's version object map (the "version map") for the running game build, instead of from numbers built into the DLL.
- **A missing game value no longer refuses the plugin.** If the version map has no row for your game build, only the part that needs it turns off (spawn time slice or rail and belt budget) and the plugin stays loaded. `betterloading status` says "not available on this game build" for that part.
- **Loads on more ModLoaders.** It needs plugin interface 73 (ModLoader v1.23.0 or newer).
- **The per-frame spawn cap patch is gone.** The game removed that cap, so there is nothing left to lift. The `betterloading cap` command is removed with it.
- **`betterloading status` is shorter.** It no longer prints the failed-spawn retry interval or the rail ramp times, which the plugin never changed.
