// Removes the command registered under a key: frees its entry, forgets the key and clears the function in the Lua table.
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <hash_map>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>

struct lua_State_008B5A40;
struct sDbgCtx_008B5A40;
typedef int (*lua_CFunction)(lua_State_008B5A40 *L);
template <int N> struct Idx_008B5A40 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B5A40<N>) = 0; };
template <> struct Fill<0> {};
class cSCLua_008B5A40 : public Fill<4>
{
public:
	virtual lua_State_008B5A40 *GetContext_008B5A40() = 0;      // 4
	virtual sDbgCtx_008B5A40 *GetUserContext_008B5A40() = 0;          // 5
	virtual void s6_008B5A40() = 0; virtual void s7_008B5A40() = 0; virtual void s8_008B5A40() = 0; virtual void s9_008B5A40() = 0;
	virtual int V10_008B5A40() = 0;
	virtual void s11_008B5A40() = 0; virtual void s12_008B5A40() = 0; virtual void s13_008B5A40() = 0;
	virtual int GetTop_008B5A40() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue_008B5A40(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop(int n) = 0;            // 19
	virtual void s20_008B5A40() = 0; virtual void s21_008B5A40() = 0; virtual void s22_008B5A40() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24_008B5A40() = 0; virtual void s25_008B5A40() = 0; virtual void s26_008B5A40() = 0; virtual void s27_008B5A40() = 0;
	virtual void s28_008B5A40() = 0; virtual void s29_008B5A40() = 0; virtual void s30_008B5A40() = 0; virtual void s31_008B5A40() = 0;
	virtual void s32_008B5A40() = 0; virtual void s33_008B5A40() = 0; virtual void s34_008B5A40() = 0; virtual void s35_008B5A40() = 0;
	virtual void s36_008B5A40() = 0; virtual void s37_008B5A40() = 0; virtual void s38_008B5A40() = 0; virtual void s39_008B5A40() = 0;
	virtual void s40_008B5A40() = 0; virtual void s41_008B5A40() = 0; virtual void s42_008B5A40() = 0; virtual void s43_008B5A40() = 0;
	virtual void s44_008B5A40() = 0; virtual void s45_008B5A40() = 0; virtual void s46_008B5A40() = 0; virtual void s47_008B5A40() = 0;
	virtual void PushNil() = 0; virtual void PushNumber_008B5A40(double n) = 0; virtual void s50_008B5A40() = 0;
	virtual void PushString(const char *s) = 0;                    // 51
	virtual void PushCClosure_008B5A40(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53_008B5A40() = 0;
	virtual void PushLightUserData_008B5A40(void *p) = 0;                   // 54
	virtual void *PushNewUserData_008B5A40(unsigned sz) = 0;                    // 55
	virtual void PushNewTable_008B5A40() = 0;                                   // 56
	virtual void s57_008B5A40() = 0;
	virtual void RawGet(int idx) = 0;                              // 58
	virtual void s59_008B5A40() = 0; virtual void s60_008B5A40() = 0; virtual void s61_008B5A40() = 0; virtual void s62_008B5A40() = 0;
	virtual void s63_008B5A40() = 0; virtual void s64_008B5A40() = 0;
	virtual void RawSet(int idx) = 0;                              // 65
	virtual void s66_008B5A40() = 0; virtual void s67_008B5A40() = 0;
	virtual void SetMetaTable_008B5A40(int idx) = 0;                        // 68
};

struct sCommandEntry_008B5A40 { int key; cRZString a; cRZString b; sCommandEntry_008B5A40(); sCommandEntry_008B5A40(const sCommandEntry_008B5A40 &o); };
typedef std::hash_map<unsigned, int> IndexMap_008B5A40;
struct cGZLua5CommandGenerator_008B5A40
{
	void *vtable; void *vtable2;
	cSCLua_008B5A40 *win;                     // +8
	std::vector<sCommandEntry_008B5A40> entries;     // +0xc
	std::list<long> freeList;        // +0x18 (long: its push_back is the copy at 0x004B0BE0, the int one is 0x00427640)
	IndexMap_008B5A40 indexByKey;             // +0x1c
	char pad_0x30[0x3c - 0x1c - sizeof(IndexMap_008B5A40)];
	cRZString name;                  // +0x3c
	bool RegisterCommand_008B5A40(int key, cIGZString *a, cIGZString *b);
	bool UnregisterCommand(int key, int, int);
	cSCLua_008B5A40 *GetScript_008B5A40() { return win; }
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
// submitted: noratheexplora; model Claude Opus 5.6
