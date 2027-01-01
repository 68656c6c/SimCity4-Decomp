// Removes the command registered under a key: frees its entry, forgets the key and clears the function in the Lua table.
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <hash_map>
#include "cRZString.h"
#include "cSCLua.h"

#include <new>

struct sCommandEntry_008B5A40 { int key; cRZString a; cRZString b; sCommandEntry_008B5A40(); sCommandEntry_008B5A40(const sCommandEntry_008B5A40 &o); };
typedef std::hash_map<unsigned, int> IndexMap_008B5A40;
struct cGZLua5CommandGenerator_008B5A40
{
	void *vtable; void *vtable2;
	cSCLua *win;                     // +8
	std::vector<sCommandEntry_008B5A40> entries;     // +0xc
	std::list<long> freeList;        // +0x18 (long: its push_back is the copy at 0x004B0BE0, the int one is 0x00427640)
	IndexMap_008B5A40 indexByKey;             // +0x1c
	char pad_0x30[0x3c - 0x1c - sizeof(IndexMap_008B5A40)];
	cRZString name;                  // +0x3c
	bool RegisterCommand_008B5A40(int key, cIGZString *a, cIGZString *b);
	bool UnregisterCommand(int key, int, int);
	cSCLua *GetScript_008B5A40() { return win; }
};
#pragma code_seg(".text$008B5A40")
bool cGZLua5CommandGenerator_008B5A40::UnregisterCommand(int key, int, int)
{
	IndexMap_008B5A40::iterator found = indexByKey.find(key);
	if (found != indexByKey.end())
	{
		long index = (*found).second;
		if (index < (int)entries.size() && index >= 0)
		{
			sCommandEntry_008B5A40 &entry = entries[index];
			if (entry.key == key)
			{
				freeList.push_back(index);
				indexByKey.erase(found);
				GetScript_008B5A40()->PushString(((cIGZString *)&name)->ToChar());
				GetScript_008B5A40()->RawGet(-10001);
				if (GetScript_008B5A40()->Type(-1) == 5)
				{
					GetScript_008B5A40()->PushString(((cIGZString *)&entry.a)->ToChar());
					GetScript_008B5A40()->PushNil();
					GetScript_008B5A40()->RawSet(-3);
				}
				GetScript_008B5A40()->Pop(1);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
