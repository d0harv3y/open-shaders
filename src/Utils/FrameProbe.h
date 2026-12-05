#pragma once

#include <cstdlib>

namespace Util::FrameProbe
{
	/// True when env var is set to the single character '1'.
	inline bool EnvIsOne(const char* a_name)
	{
		const char* value = std::getenv(a_name);
		return value && value[0] == '1';
	}

	/// Upstream InitD3D Menu::Init timing (default: defer to first Present).
	inline bool EagerMenuInit()
	{
		return EnvIsOne("OPEN_SHADERS_EAGER_MENU_INIT");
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
