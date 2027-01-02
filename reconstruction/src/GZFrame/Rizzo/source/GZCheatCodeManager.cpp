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

inline const uint32_t &MinU(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }
struct cTgtF71
{
	virtual void t0();
	virtual void t1();
	virtual void t2();
	virtual bool DoMessage(void *m);
};
struct sMsgF71 { uint32_t type, data1; const void *data2; uint32_t data3; };
class cMsg2F71
{
public:
	virtual void m0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void m3();
	virtual void m4();
	virtual void SetType(uint32_t t);
	virtual void m6(); virtual void m7(); virtual void m8(); virtual void m9(); virtual void m10();
	virtual void SetData1(uint32_t v);
	virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16();
	virtual void SetPtr2(const void *p);
	static void *operator new(size_t size);   // 0x009133DA
	cMsg2F71();                               // 0x009134D6
	uint8_t data[0x2C - 4];
};
struct sSvcF71 { void Ctor(uint32_t id, int prio); void Dtor(); };   // 0x0091DE0F, 0x0091DD53
struct sListCtorA { void C(const char *a); void D(); };   // 0x0091ADA7, dtor 0x009D7712
struct sListCtorB { void C(const char *a); void D(); };   // 0x009A88C4, dtor 0x0096EDBC
struct sMapCtor { void C(); void D(); };                  // 0x0065E8C0, dtor 0x0046F9D0
struct sStrDtor { void D(); };                            // 0x00414250
void __cdecl RZSTLFree(void *p);                          // 0x0090CF63
struct sDate8 { sDate8(); uint32_t a, b; };   // cRZDate (0x0091307C)

struct cSub8
{
	virtual void d0();
	virtual void d1();
	virtual void d2();
	virtual void Del(int flags);
};
struct cSysSvc { bool QI(uint32_t iid, void **out); };   // 0x0091DD67

#pragma code_seg(".text$00920B39")
bool sKey2::operator==(const sKey2 &o) const
{
	return b == o.b && a == o.a;
}

#pragma code_seg(".text$00920BF0")
uint32_t cGZCheatCodeManager::Release()
{
	if (refCount > 1)
		return --refCount;
	((cSub8 *)((char *)this + 8))->Del(1);
	return 0;
}

#pragma code_seg(".text$00920C0A")
bool cGZCheatCodeManager::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 0xA1085722)
		goto ok;
	if (iid == 1)
		goto ok;
	return ((cSysSvc *)((char *)this + 4))->QI(iid, out);
ok:
	*out = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$00920C35")
void cGZCheatCodeManager::EnableCheatCodeHistory(bool b)
{
	historyEnabled = b;
}

#pragma code_seg(".text$00920C43")
bool cGZCheatCodeManager::SetEnableDisableStrings(const cIGZString &a, const cIGZString &b)
{
	cIGZString *p = &enableStr;
	*p = a;
	enableStr.MakeLower();
	p = &disableStr;
	*p = b;
	disableStr.MakeLower();
	return true;
}

#pragma code_seg(".text$00920E7E")
uint32_t cGZCheatCodeManager::HasUserUsedCheat(uint32_t id)
{
	uint32_t n = 0;
	uint32_t cnt = history.size();
	if (cnt)
	{
		sRec *p = &history[0];
		do
		{
			if (p->id == id && p->c == 0)
				++n;
			++p;
		} while (--cnt);
	}
	return n;
}

#pragma code_seg(".text$00920EA8")
bool cGZCheatCodeManager::SetStateShouldBeSaved(uint32_t id, bool save)
{
	std::list<sCheat>::iterator e = cheats.end();
	for (std::list<sCheat>::iterator it = cheats.begin(); it != e; ++it)
		if (it->id == id)
		{
			it->state = save;
			return true;
		}
	return false;
}

#pragma code_seg(".text$00920FA0")
bool cGZCheatCodeManager::RemoveNotification(cIGZUnknown *target, uint32_t id)
{
	sKey2 k;
	k.a = (uint32_t)target;
	k.b = id;
	std::list<sKey2>::iterator it = std::find(targets.begin(), targets.end(), k);
	if (it != targets.end())
	{
		targets.erase(it);
		target->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00921000")
bool cGZCheatCodeManager::RemoveNotification2(cIGZUnknown *target, uint32_t id)
{
	sKey2 k;
	k.a = (uint32_t)target;
	k.b = id;
	std::list<sKey2>::iterator it = std::find(targets2.begin(), targets2.end(), k);
	if (it != targets2.end())
	{
		targets2.erase(it);
		target->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00921215")
bool cGZCheatCodeManager::GetCheatState(uint32_t id)
{
	return states.find(id) != states.end();
}

#pragma code_seg(".text$0092124C")
bool cGZCheatCodeManager::AddNotification(cIGZUnknown *target, uint32_t id)
{
	sKey2 k;
	k.a = (uint32_t)target;
	k.b = id;
	if (std::find(targets.begin(), targets.end(), k) == targets.end())
	{
		targets.push_back(k);
		target->AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009212A6")
bool cGZCheatCodeManager::AddNotification2(cIGZUnknown *target, uint32_t id)
{
	sKey2 k;
	k.a = (uint32_t)target;
	k.b = id;
	if (std::find(targets2.begin(), targets2.end(), k) == targets2.end())
	{
		targets2.push_back(k);
		target->AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00921300")
void cGZCheatCodeManager::ClearAllEnabledCheatStates()
{
	states.erase(states.begin(), states.end());
}

#pragma code_seg(".text$00921310")
void cGZCheatCodeManager::ClearCheatCodeHistory()
{
	history.clear();
}

#pragma code_seg(".text$00921150")
uint32_t cGZCheatCodeManager::GetCheatsWithEnabledStates(uint32_t *ids, uint32_t *count)
{
	if (ids)
	{
		*count = MinU(*count, states.size());
		std::set<uint32_t, sLessU>::iterator it = states.begin();
		for (uint32_t i = 0; i < *count; i++, ++it)
			ids[i] = *it;
	}
	else
		*count = states.size();
	return *count;
}

#pragma code_seg(".text$009211C3")
uint32_t cGZCheatCodeManager::GetListOfAllCheatStrings(cIGZString **out, uint32_t *count)
{
	if (*count)
	{
		uint32_t max = *count;
		*count = 0;
		for (std::list<sCheat>::iterator it = cheats.begin(); it != cheats.end(); ++it)
		{
			if (*count >= max)
				break;
			out[*count] = &it->name;
			++*count;
		}
		return *count;
	}
	return cheats.size();
}

#pragma code_seg(".text$009215A3")
void cGZCheatCodeManager::AddCheatCodeHistoryRecord(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	if (historyEnabled)
	{
		sRec r;
		r.id = a;
		r.b = b;
		r.c = c;
		r.d = d;
		history.push_back(r);
	}
}

#pragma code_seg(".text$009215D7")
bool cGZCheatCodeManager::SetCheatState(uint32_t id, bool state)
{
	sDate8 date;
	if (state)
	{
		states.insert(id);
		AddCheatCodeHistoryRecord(id, date.b, 1, 0);
	}
	else
	{
		states.erase(id);
		AddCheatCodeHistoryRecord(id, date.b, 2, 0);
	}
	return true;
}

#pragma code_seg(".text$009214DB")
bool cGZCheatCodeManager::SetCheatCodeSaveData(const void *buf, uint32_t size)
{
	if (buf && size >= 4)
	{
		const uint32_t *p = (const uint32_t *)buf;
		uint32_t padded = *++p;
		uint32_t pwLen = *++p;
		const uint32_t *data = p + 1;
		if (password)
			delete[] password;
		password = new uint8_t[pwLen];
		memcpy(password, data, pwLen);
		const uint32_t *q = (const uint32_t *)((const char *)data + padded);
		int n = *q++ >> 4;
		for (; n > 0; n--)
		{
			sRec r;
			r.id = *q++;
			r.b = *q++;
			r.c = *q++;
			r.d = *q++;
			history.push_back(r);
		}
		int m = *q++;
		for (; m > 0; m--)
		{
			uint32_t v = *q;
			states.insert(v);
			q++;
		}
	}
	return true;
}

#pragma code_seg(".text$009217F2")
sCheat::sCheat(const sCheat &o) : name(o.name), id(o.id), state(o.state)
{
}

#pragma code_seg(".text$00921817")
bool cGZCheatCodeManager::UnregisterCheatCode(uint32_t id)
{
	std::list<sCheat>::iterator e = cheats.end();
	for (std::list<sCheat>::iterator it = cheats.begin(); it != e; ++it)
		if (it->id == id)
		{
			cheats.erase(it);
			return true;
		}
	return false;
}

#pragma code_seg(".text$00921B38")
bool cGZCheatCodeManager::RegisterCheatCode(uint32_t id, const cIGZString &nm)
{
	for (std::list<sCheat>::iterator it = cheats.begin(); it != cheats.end(); ++it)
		if (nm.IsEqual(&it->name, true))
			return false;
	sCheat item;
	cIGZString *p = &item.name;
	*p = nm;
	item.id = id;
	item.state = true;
	cheats.push_back(item);
	return true;
}

#pragma code_seg(".text$00920ECE")
bool cGZCheatCodeManager::SendCheatNotifications(const cIGZString &str, uint32_t id)
{
	if (enabled)
	{
		sMsgF71 m;
		m.type = 0;
		m.data1 = 0;
		m.data2 = 0;
		m.data3 = 0;
		for (std::list<sKey2>::iterator it = targets.begin(); it != targets.end(); ++it)
		{
			if (it->b == id || it->b == 0)
			{
				m.type = 0x230E27AC;
				m.data1 = id;
				m.data2 = &str;
				((cTgtF71 *)it->a)->DoMessage(&m);
			}
		}
		for (std::list<sKey2>::iterator it2 = targets2.begin(); it2 != targets2.end(); ++it2)
		{
			if (it2->b == id || it2->b == 0)
			{
				cMsg2F71 *msg = new cMsg2F71;
				msg->AddRef();
				msg->SetType(0x230E27AC);
				msg->SetData1(id);
				msg->SetPtr2(&str);
				((cTgtF71 *)it2->a)->DoMessage(msg);
				msg->Release();
			}
		}
	}
	return false;
}

#pragma code_seg(".text$00921A6B")
void cGZCheatCodeManager::Dtor()
{
	((void **)this)[0] = (void *)0xACFCD0;
	((void **)this)[1] = (void *)0xACFC98;
	((void **)this)[2] = (void *)0xACFC80;
	delete[] password;
	password = 0;
	passwordLen = 0;
	((sStrDtor *)&disableStr)->D();
	((sStrDtor *)&enableStr)->D();
	void *hb = ((void **)this)[0x40 / 4];
	if (hb)
		RZSTLFree(hb);
	((sMapCtor *)&states)->D();
	((sListCtorB *)&targets2)->D();
	((sListCtorB *)&targets)->D();
	((sListCtorA *)&cheats)->D();
	((sSvcF71 *)((char *)this + 4))->Dtor();
}

#pragma code_seg(".text$00921B02")
cGZCheatCodeManager *cGZCheatCodeManager::SDel(unsigned flags)
{
	Dtor();
	if (flags & 1)
		::operator delete(this);
	return this;
}

#pragma code_seg()
