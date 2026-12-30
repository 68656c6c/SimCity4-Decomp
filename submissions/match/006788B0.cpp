#include <string>
#include <vector>
#include <map>
#include <hash_map>

class __declspec(novtable) cIString_006788B0
{
public:
	virtual void StringMethod();
};

class cRZString_006788B0 : public cIString_006788B0, public std::string   // vtable 0x00A80810
{
public:
	cRZString_006788B0() : refCount(0) {}
	virtual void StringMethod();

private:
	int refCount;
};

class cInterfaceA_006788B0
{
public:
	virtual void MethodA();
};

class cInterfaceB_006788B0
{
public:
	virtual void MethodB();
};

class cInterfaceC_006788B0 : public virtual cInterfaceB_006788B0
{
public:
	virtual void MethodB();
	virtual void MethodC();
};

struct tRecord_006788B0 { int unknown[5]; };

class cResource_006788B0 : public cInterfaceA_006788B0, public virtual cInterfaceB_006788B0, public virtual cInterfaceC_006788B0
{
public:
	cResource_006788B0();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	int f08, f0c;
	std::hash_map<long, long> map1;      // +0x10
	std::vector<int> items1, items2;     // +0x24
	std::map<long, tRecord_006788B0> records;   // +0x3c
	std::vector<long> items3;            // +0x48
	cRZString_006788B0 name;                    // +0x54
	int f68;
	std::hash_map<long, long> map2;      // +0x6c
	std::vector<int> items4;             // +0x80
};

#pragma code_seg(".text$006788B0")
cResource_006788B0::cResource_006788B0()
	: f08(0), f0c(1), f68(0)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/nSCRes/GM1314_006788B0_MU.cpp
// replaces-volatile: constructor with virtual base classes
