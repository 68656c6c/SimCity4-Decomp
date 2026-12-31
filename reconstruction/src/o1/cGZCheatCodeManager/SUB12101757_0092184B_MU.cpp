// flags: o1
// near misses of dec/f71_cheat.cpp: GetCheatCodeSaveData_0092184B (frame/register allocation), DoesCheatCodeMatch (local slot order),
// EnableCheatCodes_0092184B (slot of the empty helper object / n), Ctor_0092184B (lea scheduling)
// cGZCheatCodeManager (Mac name; vtable 0x00ACFCD0, secondary vtables at +4/+8).
// Small methods. Slot order follows gzcom-dll's cIGZCheatCodeManager.
#include <string>
#include "gzcom.h"

#include <list>
#include <string.h>
#include <vector>
#include <set>
#include <algorithm>
#include "cRZString.h"
#include "cGZCheatCodeManager.h"

inline const uint32_t &MinU_0092184B(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }

#pragma code_seg(".text$0092184B")
uint32_t cGZCheatCodeManager::DoesCheatCodeMatch(const cIGZString &str, uint32_t *id)
{
	*id = 0;
	if (enabled && str.Strlen())
	{
		cRZString item(str);
		cRZString buf;
		item.MakeLower();
		for (std::list<sCheat>::iterator it = cheats.begin(); it != cheats.end(); ++it)
		{
			sCheat &c = *it;
			buf = c.name;
			buf.MakeLower();
			if (item.std::string::find(buf) == 0)
			{
				*id = c.id;
				return (item.size() == buf.size()) ? 2 : 1;
			}
		}
	}
	return 0;
}
#pragma code_seg()

// submitted: e9-a; model claude-fable-5-2
