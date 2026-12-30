#include <vector>

class cInterfaceA_00761790
{
public:
	virtual void MethodA();
};

class cRZUnknown_00761790
{
public:
	cRZUnknown_00761790();   // 0x0090DA1E
	virtual void UnknownMethod();

private:
	int refCount;
};

class cInterfaceC_00761790
{
public:
	cInterfaceC_00761790() : f04(false), f08(0), f0c(false) {}
	virtual void MethodC();

private:
	bool f04;
	int f08;
	bool f0c;
};

class cObject_00761790 : public cInterfaceA_00761790, public cRZUnknown_00761790, public cInterfaceC_00761790
{
public:
	cObject_00761790();
	virtual void MethodA();
	virtual void UnknownMethod();
	virtual void MethodC();

private:
	int unknown1c[6];
	std::vector<int> items;     // +0x34
	int f40;
	int unknown44[13];
	bool f78;
	int unknown7c[4];
	int left, top, right, bottom;   // +0x8c, an empty rectangle at first
	int f9c, fa0;
	int unknowna4[4];
	int fb4;
};

#pragma code_seg(".text$00761790")
cObject_00761790::cObject_00761790()
	: f40(0), f78(false), f9c(0), fa0(0), fb4(0)
{
	top = 0x7fffffff;
	left = 0x7fffffff;
	bottom = 0x80000000;
	right = 0x80000000;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSTEWaterRipple/GM1173_00761790_M.cpp
// replaces-volatile: constructor with real base classes and a vector member
