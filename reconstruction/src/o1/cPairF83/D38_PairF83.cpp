// flags: o1
// A pair of references with a message base, and a holder of one node (vtables 0x00AD1638 and 0x00AD1708).
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include <vector>

// smart pointer; the constructor from a pointer adds a reference
template <class T> struct tRefPtr
{
	tRefPtr() : object(0) {}
	tRefPtr(T *other);   // 0x004F20C0
	~tRefPtr() { if (object) object->Release(); }
	T *object;
};

class cInterfaceF83
{
public:
	virtual void Method0();
};

class cMessageBaseF83   // 0x2c bytes
{
public:
	cMessageBaseF83();    // 0x009134D6
	~cMessageBaseF83();   // 0x009133AB
	virtual void Method1();

private:
	unsigned unknown04[10];
};

class cPairF83 : public cInterfaceF83, public cMessageBaseF83
{
public:
	cPairF83();
	~cPairF83();
	virtual void Method0();
	virtual void Method1();

private:
	tRefPtr<cIGZUnknown> first;    // +0x30
	tRefPtr<cIGZUnknown> second;   // +0x34
};

#pragma code_seg(".text$009299F5")
cPairF83::~cPairF83()
{
}

#pragma code_seg(".text$00929C2B")
cPairF83::cPairF83()
{
}
#pragma code_seg()

class cNodeF83 : public cIGZUnknown   // 0x28 bytes
{
public:
	cNodeF83();   // 0x0092A5B0
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

private:
	unsigned unknown04[9];
};

class cHolderF83
{
public:
	cHolderF83();
	~cHolderF83();
	virtual void Method0();

private:
	unsigned f4;
	tRefPtr<cIGZUnknown> f8;
	std::vector<cRZString> strings;              // +0x0c
	tRefPtr<cIGZUnknown> node;     // +0x18
};

#pragma code_seg(".text$0092A514")
cHolderF83::~cHolderF83()
{
}

#pragma code_seg(".text$0092A6C4")
cHolderF83::cHolderF83()
	: f4(0), node(new cNodeF83)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
