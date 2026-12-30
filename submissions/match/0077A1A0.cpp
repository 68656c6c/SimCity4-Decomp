#include <vector>

class cIControl_0077A1A0
{
public:
	virtual void vfn_0x00();
	virtual unsigned AddRef();
	virtual unsigned Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual int vfn_0x88();
	virtual void vfn_0x8c();
	virtual int vfn_0x90();
};

class cIWindow_0077A1A0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c(int value);
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
};

class cIView_0077A1A0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void vfn_0xa8();
	virtual void vfn_0xac();
	virtual void vfn_0xb0();
	virtual void vfn_0xb4();
	virtual void vfn_0xb8();
	virtual void vfn_0xbc();
	virtual void vfn_0xc0();
	virtual void vfn_0xc4();
	virtual void vfn_0xc8();
	virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual void vfn_0xd4();
	virtual void vfn_0xd8();
	virtual void vfn_0xdc();
	virtual void vfn_0xe0();
	virtual void vfn_0xe4();
	virtual void vfn_0xe8();
	virtual void vfn_0xec();
	virtual void vfn_0xf0();
	virtual void vfn_0xf4();
	virtual cIWindow_0077A1A0 *GetWindow();   // +0xf8
};

class cISimulator_0077A1A0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
};

extern cIView_0077A1A0 *gView_0077A1A0;             // 0x00B43CEC
extern cISimulator_0077A1A0 *gSimulator_0077A1A0;   // 0x00B43D5C

struct tControlPtr_0077A1A0
{
	tControlPtr_0077A1A0(cIControl_0077A1A0 *control) : object(control) { if (object) object->AddRef(); }
	~tControlPtr_0077A1A0() { if (object) object->Release(); }
	cIControl_0077A1A0 *operator->() const { return object; }
	cIControl_0077A1A0 *object;
};

struct tEntry_0077A1A0
{
	int id;
	cIControl_0077A1A0 *control;
};

class cSC4SubBudgetWindow_0077A1A0
{
public:
	bool Shutdown();

private:
	bool Finish(int *a, unsigned id);   // 0x00779850

	char pad_0x00[0x0c];
	int *f0c;
	char pad_0x10[0x10];
	int state;                          // +0x20
	char pad_0x24[0x44];
	std::vector<tEntry_0077A1A0> entries;      // +0x68
};

#pragma code_seg(".text$0077A1A0")
bool cSC4SubBudgetWindow_0077A1A0::Shutdown()
{
	if (state == 2)
	{
		cIWindow_0077A1A0 *window = gView_0077A1A0->GetWindow();
		for (unsigned i = 0; i < entries.size(); i++)
		{
			tControlPtr_0077A1A0 control(entries[i].control);
			if (control->vfn_0x90() & 1)
				control->vfn_0x88();
		}
		window->vfn_0x6c(0);
		window->vfn_0x7c();
	}
	gSimulator_0077A1A0->vfn_0x34();
	if (f0c)
		return Finish(f0c, 0x42b7c353);
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4SubBudgetWindow/GM194_0077A1A0_M.cpp
// replaces-volatile: std::vector and a smart pointer
