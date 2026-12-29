// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#define F_00427540(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// command tools created by the MySim (ChangeHouse, ChangeJob_00427540, Dispatch)
// --- stand-in interfaces (slot index in the name)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV_00427540
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03_00427540();
	virtual void pad04_00427540();
	virtual void pad05_00427540();
	virtual void pad06_00427540();
	virtual void pad07_00427540();
	virtual void pad08_00427540();
	virtual void pad09_00427540();
	virtual void pad0a_00427540();
	virtual void pad0b_00427540();
	virtual void pad0c_00427540();
	virtual void pad0d_00427540();
	virtual void pad0e_00427540();
	virtual void pad0f_00427540();
	virtual int v10_00427540();
};

struct M : MV_00427540
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0_00427540();
	void Fn426DF0_00427540(uint32_t id);
	bool Fn426480_00427540();
	bool Fn426BA0_00427540();
	void Fn426000_00427540();
	bool Fn426580_00427540(int a, int b);
	void Fn426FA0_00427540();
	void Fn426570_00427540(char c);
	int Fn426950_00427540();
	void Fn426EA0_00427540();
	int Fn426560_00427540();
};

#include <list>
#include <vector>

struct BX_00427540
{
	virtual void pad00_00427540() = 0;
	virtual void pad01_00427540() = 0;
	virtual void pad02_00427540() = 0;
	virtual void pad03_00427540() = 0;
	virtual void pad04_00427540() = 0;
	virtual void pad05_00427540() = 0;
	virtual void pad06_00427540() = 0;
	virtual void pad07_00427540() = 0;
	virtual void pad08_00427540() = 0;
	virtual void pad09_00427540() = 0;
	virtual void pad0a_00427540() = 0;
	virtual void pad0b_00427540() = 0;
	virtual void pad0c_00427540() = 0;
	virtual void pad0d_00427540() = 0;
	virtual void s0e(int a, int b) = 0;
	virtual bool s0f_00427540(int a) = 0;
	virtual int s10_00427540() = 0;
	virtual void pad11_00427540() = 0;
	virtual void pad12_00427540() = 0;
	virtual void pad13_00427540() = 0;
	virtual void pad14_00427540() = 0;
	virtual void pad15_00427540() = 0;
	virtual void pad16_00427540() = 0;
	virtual void pad17_00427540() = 0;
	virtual void s18_00427540(int a) = 0;
};

struct BObj_00427540
{
	virtual void pad00_00427540() = 0;
	virtual void pad01_00427540() = 0;
	virtual void pad02_00427540() = 0;
	virtual void pad03_00427540() = 0;
	virtual BX_00427540 *s04_00427540() = 0;
	virtual void pad05_00427540() = 0;
	virtual void pad06_00427540() = 0;
	virtual void pad07_00427540() = 0;
	virtual void pad08_00427540() = 0;
	virtual void pad09_00427540() = 0;
	virtual void pad0a_00427540() = 0;
	virtual void pad0b_00427540() = 0;
	virtual bool s0c() = 0;
	virtual void s0d_00427540(int a, int b) = 0;
	virtual bool s0e(int a) = 0;
};

struct BRec_00427540
{
	BObj_00427540 *p;
	int b;
	int c;
};

struct MB_00427540 : M
{
	bool Fn427490_00427540(int which, int arg);
	void Fn427690_00427540();
	void Fn4276E0_00427540(int which, int idx);
	void simulate_balloons_00427540(bool all);
	BObj_00427540 *Fn427540(int which);
};

//@@block 00427540
#pragma code_seg(".text$00427540")
BObj_00427540 *MB_00427540::Fn427540(int which)
{
    Fn427490_00427540(which, 4);
    std::list<int> &l = (which == 1) ? F_00427540(std::list<int>, 0x230) : F_00427540(std::list<int>, 0x22c);
    for (;;)
    {
        std::list<int>::iterator it = l.begin();
        if (it != l.end())
        {
            long idx = *it;
            if (idx >= 0 && (unsigned)idx < F_00427540(std::vector<BRec_00427540>, 0x214).size())
            {
                BObj_00427540 *p = F_00427540(std::vector<BRec_00427540>, 0x214)[idx].p;
                if (!p->s0e(4) && p->s0c())
                {
                    return p;
                }
            }
            Fn427490_00427540(which, 0xffff);
        }
        else
        {
            return 0;
        }
    }
}
#pragma code_seg()
