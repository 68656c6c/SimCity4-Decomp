// flags: o1
// near misses of dec/f71_cheat.cpp: GetCheatCodeSaveData (frame/register allocation), DoesCheatCodeMatch (local slot order),
// EnableCheatCodes (slot of the empty helper object / n), Ctor (lea scheduling)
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

inline const uint32_t &MinU(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }
struct sSvcF71 { void Ctor(uint32_t id, int prio); void Dtor(); };   // 0x0091DE0F, 0x0091DD53
struct sListCtorA { void C(const char *a); void D(); };   // 0x0091ADA7, dtor 0x009D7712
struct sListCtorB { void C(const char *a); void D(); };   // 0x009A88C4, dtor 0x0096EDBC
struct sMapCtor { void C(); void D(); };                  // 0x0065E8C0, dtor 0x0046F9D0
struct sStrCtor { void C(); };                            // 0x00578390
extern const char *gCheatStrA;                            // 0x00B169A8
extern const char *gCheatStrB;                            // 0x00B169AC

#pragma code_seg(".text$00921970")
cGZCheatCodeManager *cGZCheatCodeManager::Ctor()
{
	char al;
	((void **)this)[0] = (void *)0xACFC10;
	((sSvcF71 *)((char *)this + 4))->Ctor(0x69D9E74B, 0x1312D0);
	((void **)this)[0] = (void *)0xACFCD0;
	((void **)this)[1] = (void *)0xACFC98;
	((void **)this)[2] = (void *)0xACFC80;
	refCount = 0;
	historyEnabled = true;
	((sListCtorA *)&cheats)->C(&al);
	((sListCtorB *)&targets)->C(&al);
	((sListCtorB *)&targets2)->C(&al);
	((sMapCtor *)&states)->C();
	((void **)this)[0x40 / 4] = 0;
	((void **)this)[0x44 / 4] = 0;
	{ void **p = &((void **)this)[0x48 / 4]; *p = 0; }
	((void **)this)[0x4c / 4] = 0;
	((void **)this)[0x50 / 4] = 0;
	enabled = true;
	((sStrCtor *)&enableStr)->C();
	((sStrCtor *)&disableStr)->C();
	cGZCheatCodeManager::SetEnableDisableStrings(cRZString(gCheatStrA), cRZString(gCheatStrB));
	return this;
}

#pragma code_seg()
