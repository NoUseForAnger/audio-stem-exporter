#include <obs-module.h>
#ifdef MW_ENABLE_FRONTEND
#include <obs-frontend-api.h>
#endif
#include "mp3-writer-filter.hpp"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-mp3-writer", "en-US")

MODULE_EXPORT const char *obs_module_description(void)
{
	return "Audio Stem Exporter for OBS — record any audio source directly "
	       "to MP3, WAV, or AIFF in a real-time background thread. "
	       "Perfect for DJ mixes, stems, and multi-source sessions.";
}

bool obs_module_load(void)
{
	/*
	 * ABI version notice — diagnostic only, deliberately not a hard block.
	 *
	 * libobs only rejects modules built against a *newer* libobs:
	 *
	 *     if (ver > LIBOBS_API_VER) return MODULE_INCOMPATIBLE_VER;
	 *
	 * Older modules are loaded without comment, so a version mismatch shows
	 * up as the plugin silently not appearing, with nothing in the log to
	 * explain why. This line makes that case self-diagnosing.
	 *
	 * It warns rather than refuses on purpose: this plugin touches a small,
	 * stable slice of the API (obs_data, obs_properties, obs_register_source,
	 * one frontend dock). Diffing 31.1.1 -> 32.2.1 removed only four libobs
	 * exports, none of which we use. Hard-refusing would guarantee breakage
	 * on every future OBS major in exchange for an unlikely crash.
	 */
	const uint32_t runtime_ver = obs_get_version();
	const uint32_t runtime_major = (runtime_ver >> 24) & 0xFF;
	const uint32_t runtime_minor = (runtime_ver >> 16) & 0xFF;

	if (runtime_major != LIBOBS_API_MAJOR_VER) {
		blog(LOG_WARNING,
		     "[obs-mp3-writer] Built against OBS %d.%d, running on OBS %u.%u. "
		     "Loading anyway — this plugin uses a narrow, stable API surface — "
		     "but if anything misbehaves, get a build for OBS %u.x from "
		     "https://1134.digital/tools",
		     LIBOBS_API_MAJOR_VER, LIBOBS_API_MINOR_VER, runtime_major,
		     runtime_minor, runtime_major);
	}

	mp3_writer_filter_register();
	blog(LOG_INFO,
	     "[obs-mp3-writer] Plugin loaded (v%s, built for OBS %d.%d) on OBS %u.%u",
	     MW_PLUGIN_VERSION, LIBOBS_API_MAJOR_VER, LIBOBS_API_MINOR_VER,
	     runtime_major, runtime_minor);
	return true;
}

void obs_module_unload(void)
{
#if defined(MW_ENABLE_QT) && defined(MW_ENABLE_FRONTEND)
	obs_frontend_remove_dock("obs-mp3-writer-dock");
#endif
	blog(LOG_INFO, "[obs-mp3-writer] Plugin unloaded");
}
