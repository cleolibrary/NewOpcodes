#pragma once

#include "CLEO.h"

namespace ScriptCompat
{
	// CLEO 5 compatibility markers (values of eCLEO_Version)
	static const DWORD CLEO_VER_5 = 0x05000000;

	// Returns the script compatibility version reported by CLEO.
	// Returns 0 when the API is unavailable (CLEO builds without CLEO_GetScriptVersion),
	// which is treated as a legacy script.
	DWORD GetScriptVersion(const CScriptThread *thread);

	// True for scripts compiled for CLEO 3/4 (.cs3/.cs4) and for CLEO builds that
	// do not expose CLEO_GetScriptVersion.
	bool IsLegacyScript(const CScriptThread *thread);
}
