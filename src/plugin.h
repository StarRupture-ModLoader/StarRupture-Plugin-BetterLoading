#pragma once

#include <windows.h>
#include "plugin_interface.h"

// The lowest plugin interface level this plugin needs: 73 for the feature
// declaration (DeclareFeature). Everything else it uses is in 72 or earlier.
#define BETTERLOADING_INTERFACE_VERSION 73

// Plugin exports
extern "C" {
	__declspec(dllexport) PluginInfo* GetPluginInfo();
	__declspec(dllexport) void        OnPluginLoadHooks(IPluginSelf* self, IPluginHookScanner* scanner);
	__declspec(dllexport) bool        PluginInit(IPluginSelf* self);
	__declspec(dllexport) void        PluginShutdown();
}
