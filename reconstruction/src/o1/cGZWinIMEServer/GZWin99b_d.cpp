// flags: o1
// A table of wide strings plus the array of pointers to them (names inferred).
#include <string>
#include <vector>
#include "models/RZSysServPtr.h"
typedef unsigned short u16;
typedef std::basic_string<u16, std::char_traits<u16>, std::allocator<u16> > tWString;

class cIGZService0054B7D5 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual unsigned Get1C() = 0; };

struct PtrVec : std::vector<unsigned> { void Resize9958F0(unsigned n); };   // vector<unsigned> at 0x1C, resize(n) = 0x009958F0

struct WStrTable
{
	const u16 **data;           // 0x00
	unsigned count;             // 0x04
	unsigned f8;
	unsigned fc;
	WStrTable();                // 0x00995C3C
	std::vector<tWString> strs; // 0x10
	PtrVec ptrs;                // 0x1C
	void Rebuild995954();
	char pad28;
};

struct SvcUser
{
	char unknown_0x00[0xc];
	unsigned fc;
	unsigned f10;
	tWString name;      // 0x14
	std::vector<unsigned> v20;
	char pad2c;
	char f2d;
	SvcUser();          // 0x0099526F
	void Init994A40();
};

#pragma code_seg(".text$0099526F")
SvcUser::SvcUser()
{
	cRZSysServPtrGame<cIGZService0054B7D5, 0x0054B7D5, 0x441E5070> svc;
	cIGZService0054B7D5 *s = svc;
	if (s)
		f10 = s->Get1C();
	else
		f10 = 0;
	fc = 0;
	f2d = 0;
	Init994A40();
}

#pragma code_seg(".text$00995C3C")
WStrTable::WStrTable()
{
	cRZSysServPtrGame<cIGZService0054B7D5, 0x0054B7D5, 0x441E5070> svc;
	cIGZService0054B7D5 *s = svc;
	if (s)
		fc = s->Get1C();
	else
		fc = 0;
	f8 = 0;
	pad28 = 0;
	Rebuild995954();
}

#pragma code_seg(".text$00995954")
void WStrTable::Rebuild995954()
{
	if (strs.empty())
	{
		data = 0;
		count = 0;
	}
	else
	{
		count = strs.size();
		ptrs.Resize9958F0(count);
		for (unsigned i = 0; i < count; i++)
		{
			tWString &s = strs[i];
			if (s.empty() || *(s.end() - 1) != 0)
				s.push_back(0);
			((const u16 **)&ptrs[0])[i] = s.data();
		}
		data = (const u16 **)&*ptrs.begin();
	}
}
#pragma code_seg()
