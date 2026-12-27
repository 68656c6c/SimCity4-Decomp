#include <map>
typedef unsigned int uint32_t;
class cIGZString;
struct sDebugInfo_008B5070;
struct sBreakpoint_008B5070 { char pad_0x0[0x1c]; bool enabled; };
typedef std::map<int, sDebugInfo_008B5070 *> DebugInfoMap_008B5070;
struct cGZLuaScriptServer_008B5070
{
	virtual void vfn_0x00_008B5070();
	char pad_0x4[0x3c - 4];
	DebugInfoMap_008B5070 debugInfos;   // +0x3C
	sBreakpoint_008B5070 *GetBreakpoint_008B5070(sDebugInfo_008B5070 *info, const cIGZString &source, int line, bool create, bool *created);   // 0x008B42C0
	void PostBreakpointsChanged_008B5070(uint32_t context);   // 0x008AEC60
	bool SetBreakpointEnabled(uint32_t context, const cIGZString &source, int line, bool enable);
};
#pragma code_seg(".text$008B5070")
bool cGZLuaScriptServer_008B5070::SetBreakpointEnabled(uint32_t context, const cIGZString &source, int line, bool enable)
{
	DebugInfoMap_008B5070::iterator it = debugInfos.find(context);
	if (it != debugInfos.end())
	{
		sDebugInfo_008B5070 *info = it->second;
		if (info)
		{
			bool created = false;
			sBreakpoint_008B5070 *breakpoint = GetBreakpoint_008B5070(info, source, line, true, &created);
			bool changed;
			if (breakpoint && breakpoint->enabled != enable)
			{
				breakpoint->enabled = enable;
				changed = true;
			}
			else
				changed = created;
			if (changed)
				PostBreakpointsChanged_008B5070(context);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
