// flags: o1
// near misses of dec/f71_cheat.cpp: GetCheatCodeSaveData_0092131E (frame/register allocation), DoesCheatCodeMatch_0092131E (local slot order),
// EnableCheatCodes (slot of the empty helper object / n), Ctor_0092131E (lea scheduling)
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
#include "sCodec.h"

inline const uint32_t &MinU_0092131E(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }

#pragma code_seg(".text$0092131E")
bool cGZCheatCodeManager::EnableCheatCodes(bool enable, const cIGZString &key)
{
	if (key.Strlen() > 0x40)
		return false;
	if (enable)
	{
		if (!enabled)
		{
			if (password)
			{
				sCodec c;
				c.v = c.DecodedSize(password);
				if (key.Strlen() != c.v)
					return false;
				if (c.v <= 0x40)
				{
					unsigned char buf[0x100];
					unsigned int w = c.ReadWord((unsigned int *)password);
					if (c.Decode(password, w, buf, &c.v))
					{
						if (memcmp(key.Data(), buf, c.v) != 0)
							return false;
					}
				}
				delete[] password;
				password = 0;
				passwordLen = 0;
			}
			enabled = true;
			SendCheatNotifications(cRZString(), 0x30E27B7);
			return true;
		}
	}
	else if (enabled)
	{
		if (key.Strlen())
		{
			sCodec c;
			unsigned char buf[0x100];
			c.v = 0;
			if (!c.Encode((const unsigned char *)key.Data(), key.Strlen(), buf, &c.v))
				return false;
			unsigned int n = c.v;
			password = new unsigned char[n];
			memcpy(password, buf, n);
			passwordLen = n;
		}
		SendCheatNotifications(cRZString(), 0x69D9A743);
		enabled = false;
		return true;
	}
	return false;
}


#pragma code_seg()
// submitted: e2-a; model claude-fable-5-2
