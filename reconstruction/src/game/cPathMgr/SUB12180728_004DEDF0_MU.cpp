#include <string>
#include <vector>
#include "cRZString.h"
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

class cRZCriticalSection_004DEDF0_004DEDF0
{
public:
	virtual void vfn_0x0_004DEDF0();
	virtual void Lock();     // +0x4
	virtual void Unlock();   // +0x8
};

class cRZCriticalSectionHolder_004DEDF0_004DEDF0
{
public:
	cRZCriticalSectionHolder_004DEDF0_004DEDF0(cRZCriticalSection_004DEDF0_004DEDF0 *cs) : cs(cs) { cs->Lock(); }
	~cRZCriticalSectionHolder_004DEDF0_004DEDF0() { cs->Unlock(); }
	cRZCriticalSection_004DEDF0_004DEDF0 *cs;
};

extern const char *g_pathSep_004DEDF0_004DEDF0;   // 0x00B097D8
void __cdecl GetUserDataPath_004DEDF0_004DEDF0(cRZString *out);   // 0x00602210

class cPathMgr_004DEDF0
{
public:
	char pad_0x0[0xc];
	cRZCriticalSection_004DEDF0_004DEDF0 lock;   // +0xc
	char pad_0x10[0x1c];
	cRZString path;                     // +0x2c
	bool GetPath(cRZString &out);
};

#pragma code_seg(".text$004DEDF0")
bool cPathMgr_004DEDF0::GetPath(cRZString &out)
{
	cRZCriticalSectionHolder_004DEDF0_004DEDF0 hold(&lock);
	if (path.empty())
	{
		cRZString dir;
		GetUserDataPath_004DEDF0_004DEDF0(&dir);
		if (!dir.empty())
		{
			out = dir + g_pathSep_004DEDF0_004DEDF0;
			return true;
		}
		return false;
	}
	out = path;
	return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
