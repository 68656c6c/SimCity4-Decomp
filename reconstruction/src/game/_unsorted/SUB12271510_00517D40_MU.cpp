#include <list>
#include "cRZAutoRefCount.h"
#include <string>
#include "gzcom.h"

// One component of a vector: a float with its own assignment (inferred; the binary keeps the by-value copy of the fill
// value on the stack, which a plain float never does; same in the matched 007CC290, 005A8ED0 and 005EE360).
struct cVectorComponent_00517D40
{
	float value;
	cVectorComponent_00517D40() {}
	cVectorComponent_00517D40 &operator=(const cVectorComponent_00517D40 &other) { value = other.value; return *this; }
};
extern cVectorComponent_00517D40 DAT_00b227cc_00517D40;                          // fill value of an unset vector component
struct cS3DVector3_00517D40
{
	cVectorComponent_00517D40 component[3];
	cS3DVector3_00517D40() { Fill(DAT_00b227cc_00517D40); }
	void Fill(cVectorComponent_00517D40 value)
	{
		for (int i = 0; i < 3; ++i)
			component[i] = value;
	}
};

// codegen-only: novtable, the binary stores only the cRZString vtable where a cRZString is built in line; without the mark cl also stores the interface vtable (172 bytes instead of 165)
class __declspec(novtable) cIGZString
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

// cRZString with its default constructor inline (the binary expands it here).
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	virtual ~cRZString();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
protected:
	uint32_t refCount;
};

// codegen-only: novtable, the constructor stores no vtable pointer of this class; its code is the same without the mark, but cl then also emits an unused vtable
class __declspec(novtable) cBase0_00517D40 { public: virtual void vfn_0_00517D40() = 0; };
class cBase1_00517D40 { public: virtual void vfn_1_00517D40(); };                // its constructor sets vtable 0x00A80784

// The destructor 0x00517F80 releases the pointers at +0x0C and +0x4C.
class cClass_00517D40_00517D40 : public cBase0_00517D40, public cBase1_00517D40
{
public:
	cClass_00517D40_00517D40();                                     // 0x00517D40
	virtual void vfn_0_00517D40();
	virtual void vfn_1_00517D40();
private:
	bool field_0x08_00517D40;
	cRZAutoRefCount<cIGZUnknown> field_0x0c;
	int field_0x10_00517D40;
	cS3DVector3_00517D40 field_0x14;
	int field_0x20_00517D40;
	bool field_0x24_00517D40, field_0x25_00517D40, field_0x26_00517D40, field_0x27_00517D40;
	cRZString field_0x28;
	int field_0x3c_00517D40;
	int field_0x40_00517D40;
	std::list<int> field_0x44;
	int field_0x48_00517D40;
	cRZAutoRefCount<cIGZUnknown> field_0x4c;
	int field_0x50_00517D40, field_0x54_00517D40, field_0x58_00517D40;
};
#pragma code_seg(".text$00517D40")
cClass_00517D40_00517D40::cClass_00517D40_00517D40()
	: field_0x08_00517D40(false), field_0x10_00517D40(0), field_0x20_00517D40(0), field_0x24_00517D40(false), field_0x25_00517D40(false), field_0x26_00517D40(false), field_0x27_00517D40(false),
	field_0x3c_00517D40(0), field_0x40_00517D40(2), field_0x48_00517D40(0), field_0x50_00517D40(0), field_0x54_00517D40(0), field_0x58_00517D40(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
