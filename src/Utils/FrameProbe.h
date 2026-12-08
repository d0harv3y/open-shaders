#pragma once

#include <cstdlib>
#include <cstring>

namespace Util::FrameProbe
{
	/// True when env var is set to the single character '1'.
	inline bool EnvIsOne(const char* a_name)
	{
		const char* value = std::getenv(a_name);
		return value && value[0] == '1';
	}

	/// Steam Frame / aarch64 Wine host (or OPEN_SHADERS_FRAME=1). OPEN_SHADERS_FRAME=0 forces off.
	inline bool IsFrameHost()
	{
		const char* forced = std::getenv("OPEN_SHADERS_FRAME");
		if (forced) {
			if (forced[0] == '0') {
				return false;
			}
			if (forced[0] == '1') {
				return true;
			}
		}
		const char* arch = std::getenv("PROCESSOR_ARCHITECTURE");
		if (arch && (_stricmp(arch, "ARM64") == 0 || _stricmp(arch, "ARM") == 0)) {
			return true;
		}
		const char* archW6432 = std::getenv("PROCESSOR_ARCHITEW6432");
		if (archW6432 && (_stricmp(archW6432, "ARM64") == 0 || _stricmp(archW6432, "ARM") == 0)) {
			return true;
		}
		const char* ident = std::getenv("PROCESSOR_IDENTIFIER");
		if (ident && (std::strstr(ident, "ARMv") != nullptr || std::strstr(ident, "ARM64") != nullptr ||
						 std::strstr(ident, "Qualcomm") != nullptr || std::strstr(ident, "Snapdragon") != nullptr)) {
			return true;
		}
		return false;
	}

	/// Upstream InitD3D Menu::Init timing (default: defer to first Present).
	/// Frame always eagers: Present detours are skipped/vtable-only and deferred Init never runs otherwise.
	inline bool EagerMenuInit()
	{
		return EnvIsOne("OPEN_SHADERS_EAGER_MENU_INIT") || IsFrameHost();
	}

	// Layer A — InitD3D after original Init3D / ReInit (OPEN_SHADERS_PROBE_SKIP_*=1)
	inline bool SkipSwapchainHooks()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_SWAPCHAIN_HOOKS");
	}
	inline bool SkipSamplerHook()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_SAMPLER_HOOK");
	}
	inline bool SkipD3DContextHooks()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_D3D_CONTEXT_HOOKS");
	}
	/// LLF shadow atlas ClearDepthStencilView swallow hook (InstallClearHook).
	/// Diagnostic peel: SKIP=1 leaves atlas resources on but does not install the hook.
	inline bool SkipAtlasClearHook()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_ATLAS_CLEAR_HOOK");
	}

	// Layer B — Menu::Init steps
	inline bool SkipMenuIcons()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_MENU_ICONS");
	}
	inline bool SkipCursorLoader()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_CURSOR_LOADER");
	}
	inline bool SkipBackgroundBlur()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_BG_BLUR");
	}
	inline bool SkipMenuUiHooks()
	{
		return EnvIsOne("OPEN_SHADERS_PROBE_SKIP_MENU_UI_HOOKS");
	}
}
