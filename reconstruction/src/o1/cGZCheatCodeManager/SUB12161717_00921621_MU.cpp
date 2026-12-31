// flags: o1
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

inline const uint32_t &MinU_00921621(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }
struct sDate8_00921621 { sDate8_00921621(); uint32_t a, b; };   // cRZDate (0x0091307C)

#pragma code_seg(".text$00921621")
bool cGZCheatCodeManager::DoDefaultCheatCodeProcessing(const cIGZString &str, uint32_t *id)
{
	*id = 0;
	if (enabled && DoesCheatCodeMatch(str, id))
	{
		sDate8_00921621 date;
		SendCheatNotifications(str, *id);
		AddHistory(*id, date.b, 0, 0);
		return true;
	}
	if (enableStr.empty() && disableStr.empty())
		return false;
	cRZString cmd_00921621(str);
	cmd_00921621.Trim();
	cmd_00921621.MakeLower();
	if (cmd_00921621.find(enableStr) == 0)
	{
		cRZString rest(cmd_00921621.Mid(enableStr.size(), (uint32_t)-1), cmd_00921621.size() - enableStr.size(), (uint32_t)-1);
		rest.LTrim();
		EnableCheatCodes(true, rest);
	}
	else if (cmd_00921621.find(disableStr) == 0)
	{
		cRZString rest(cmd_00921621.Mid(disableStr.size(), (uint32_t)-1), cmd_00921621.size() - disableStr.size(), (uint32_t)-1);
		rest.LTrim();
		EnableCheatCodes(false, rest);
	}
	else
		return false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
