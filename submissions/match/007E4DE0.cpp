#include <string>
#include <vector>

class __declspec(novtable) cIString_007E4DE0
{
public:
	virtual void StringMethod();
};

class cRZString_007E4DE0 : public cIString_007E4DE0, public std::string   // vtable 0x00A80810
{
public:
	cRZString_007E4DE0() : refCount(0) {}
	virtual void StringMethod();

private:
	int refCount;
};

class cInterfaceA_007E4DE0
{
public:
	virtual void MethodA();
};

class cInterfaceB_007E4DE0
{
public:
	virtual void MethodB();
};

class cInterfaceC_007E4DE0 : public virtual cInterfaceB_007E4DE0
{
public:
	virtual void MethodB();
	virtual void MethodC();
};

class cResource_007E4DE0 : public cInterfaceA_007E4DE0, public virtual cInterfaceB_007E4DE0, public virtual cInterfaceC_007E4DE0
{
public:
	cResource_007E4DE0();   // 0x006788B0
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	char pad_0x08[0x84];
};

class cRuleResource_007E4DE0 : public cResource_007E4DE0
{
public:
	cRuleResource_007E4DE0();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	int unknown8c;
	std::vector<int> items1, items2, items3;   // +0x90
	int unknownb4[2];
	std::vector<int> items4;                   // +0xbc
	int unknownc8;
	cRZString_007E4DE0 name1, name2;                  // +0xcc
};

#pragma code_seg(".text$007E4DE0")
cRuleResource_007E4DE0::cRuleResource_007E4DE0()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4RuleParser/GM1213_007E4DE0_M.cpp
// replaces-volatile: constructor with virtual base classes
