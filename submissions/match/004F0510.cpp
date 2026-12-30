#include <vector>

class cInterfaceA_004F0510
{
public:
	virtual void MethodA();
};

class cInterfaceB_004F0510
{
public:
	virtual void MethodB();
};

class cInterfaceC_004F0510
{
public:
	virtual void MethodC();
};

class cInterfaceD_004F0510
{
public:
	virtual void MethodD();
};

class cUnknownBase_004F0510 : public cInterfaceC_004F0510, public cInterfaceD_004F0510
{
public:
	cUnknownBase_004F0510();   // 0x005EA080

private:
	int unknown08;
};

class cInterfaceE_004F0510
{
public:
	cInterfaceE_004F0510() : f04(false), f08(0) {}
	virtual void MethodE();

private:
	bool f04;
	int f08;
};

class cObject_004F0510 : public cInterfaceA_004F0510, public cInterfaceB_004F0510, public cUnknownBase_004F0510, public cInterfaceE_004F0510
{
public:
	cObject_004F0510();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();

private:
	std::vector<int> items;   // +0x20
	int f2c, f30;
};

#pragma code_seg(".text$004F0510")
cObject_004F0510::cObject_004F0510()
	: f2c(0), f30(0)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_004F0510_M.cpp
// replaces-volatile: constructor with real base classes and a vector member
