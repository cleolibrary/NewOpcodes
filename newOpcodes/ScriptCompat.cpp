#include "ScriptCompat.h"
#include <Windows.h>

namespace
{
	typedef DWORD (WINAPI *tCLEO_GetScriptVersion)(const void *thread);

	tCLEO_GetScriptVersion ResolveGetScriptVersion()
	{
		HMODULE cleo = GetModuleHandleA("CLEO.asi");
		if(!cleo)
			return nullptr;

		// CLEO 5 exports the stdcall-decorated name (ordinal 32)
		tCLEO_GetScriptVersion proc = reinterpret_cast<tCLEO_GetScriptVersion>(
			GetProcAddress(cleo, "_CLEO_GetScriptVersion@4"));
		if(!proc)
			proc = reinterpret_cast<tCLEO_GetScriptVersion>(
				GetProcAddress(cleo, "CLEO_GetScriptVersion"));
		return proc;
	}

	tCLEO_GetScriptVersion GetScriptVersionProc()
	{
		static const tCLEO_GetScriptVersion proc = ResolveGetScriptVersion();
		return proc;
	}
}

DWORD ScriptCompat::GetScriptVersion(const CScriptThread *thread)
{
	tCLEO_GetScriptVersion proc = GetScriptVersionProc();
	if(!proc || !thread)
		return 0;
	return proc(thread);
}

bool ScriptCompat::IsLegacyScript(const CScriptThread *thread)
{
	return GetScriptVersion(thread) < CLEO_VER_5;
}
