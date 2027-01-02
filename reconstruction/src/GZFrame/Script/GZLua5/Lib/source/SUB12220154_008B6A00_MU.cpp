#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <hash_map>
#include "cRZString.h"
#include "cSCLua.h"

#include <new>

struct sCommandEntry_008B6A00 { int key; cRZString a; cRZString b; sCommandEntry_008B6A00(); sCommandEntry_008B6A00(const sCommandEntry_008B6A00 &o); };
typedef std::hash_map<unsigned, int> IndexMap_008B6A00;
// 0x8B69A0: resize with a default entry
struct cEntryVector_008B6A00 { void Resize(unsigned count); };
struct cBase0_008B6A00 { virtual void vfn_0x0(); };
struct cBase4_008B6A00 { virtual void vfn_0x0(); };
// at +8 of the whole object: vtable 0x00AC8BC4
struct cBase8_008B6A00
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual bool CommandRegistered(int key, cIGZString *a, cIGZString *b) = 0;   // slot 5
};
struct cBaseC_008B6A00 { virtual void vfn_0x0(); };
// the offsets are those from the third base class
struct cGZLua5CommandGenerator_008B6A00 : cBase0_008B6A00, cBase4_008B6A00, cBase8_008B6A00, cBaseC_008B6A00
{
	cSCLua *win;                     // +8
	std::vector<sCommandEntry_008B6A00> entries;     // +0xc
	std::list<int> freeList;         // +0x18
	IndexMap_008B6A00 indexByKey;             // +0x1c
	char pad_0x30[0x3c - 0x1c - sizeof(IndexMap_008B6A00)];
	cRZString name;                  // +0x3c
	virtual bool CommandRegistered(int key, cIGZString *a, cIGZString *b);
};
#pragma code_seg(".text$008B6A00")
bool cGZLua5CommandGenerator_008B6A00::CommandRegistered(int key, cIGZString *a, cIGZString *b)
{
	if (freeList.empty())
	{
		int n = entries.size();
		int newCount = n + 20;
		((cEntryVector_008B6A00 *)&entries)->Resize(newCount);
		while (n < newCount)
			freeList.push_back(n++);
	}
	IndexMap_008B6A00::iterator found = indexByKey.find(key);
	if (found != indexByKey.end())
	{
		int idx = (*found).second;
		if (idx < (int)entries.size() && idx >= 0)
		{
			sCommandEntry_008B6A00 &e = entries[idx];
			if (e.key == key)
				return ((cIGZString *)&e.a)->IsEqual(*a, true);
		}
	}
	bool r = true;
	int idx = freeList.front();
	freeList.pop_front();
	indexByKey[key] = idx;
	sCommandEntry_008B6A00 *e = &entries[idx];
	e->key = key;
	e->a = *a;
	e->b = *b;
	int top = win->GetTop();
	{
		cSCLua *w = win;
		w->PushString(((cIGZString *)&name)->ToChar());
	}
	win->RawGet(-10001);
	if (win->Type(-1) == 5)
	{
		{
			cSCLua *w = win;
			w->PushString(e->a.ToChar());
		}
		win->PushNumber((double)idx);
		win->PushLightUserData(this);
		win->PushLightUserData(win);
		win->PushCClosure((lua_CFunction)0x8b5b70, 3);
		win->RawSet(-3);
	}
	else
	{
		r = false;
	}
	win->SetTop(top);
	return r;
}
#pragma code_seg()
