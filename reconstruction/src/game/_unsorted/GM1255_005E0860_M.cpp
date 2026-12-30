// @place 005E0860 ??_G?$tObject_005E0860@$0A@@@QAEPAXI@Z
#include <vector>

class __declspec(novtable) cInterfaceA_005E0860
{
public:
	virtual void MethodA();
};

class __declspec(novtable) cInterfaceB_005E0860
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cInterfaceC_005E0860
{
public:
	virtual void MethodC();
};

class __declspec(novtable) cInterfaceD_005E0860
{
public:
	virtual void MethodD();
};

class __declspec(novtable) cInterfaceE_005E0860
{
public:
	virtual void MethodE();
};

// an 8 KB block of the pool the objects are allocated from
struct tPoolBlock_005E0860
{
	int unknown[2];
	void *firstFree;   // +0x08
	int usedCount;     // +0x0c, with a flag in bit 30
};

class cPool_005E0860
{
public:
	void OnBlockEmpty(tPoolBlock_005E0860 *block);       // 0x0090D031
	void OnBlockAvailable(tPoolBlock_005E0860 *block);   // 0x0090CFF9
};

extern cPool_005E0860 gPool_005E0860;

inline void PoolFree_005E0860(void *object)
{
	tPoolBlock_005E0860 *block = (tPoolBlock_005E0860 *)((unsigned)object & 0xffffe000);
	*(void **)object = block->firstFree;
	block->firstFree = object;
	int count = block->usedCount - 1;
	block->usedCount = count;
	if (count == 0)
		gPool_005E0860.OnBlockEmpty(block);
	else if (count == 0x4000003f)
		gPool_005E0860.OnBlockAvailable(block);
}

struct tBase1_005E0860 : public cInterfaceB_005E0860, public cInterfaceC_005E0860, public cInterfaceD_005E0860 { int data[4]; };
struct tBase_005E0860 : public tBase1_005E0860, public cInterfaceE_005E0860
{
	~tBase_005E0860();   // 0x005E8C40
	int data[12];
};

template <int N> class tObject_005E0860 : public cInterfaceA_005E0860, public tBase_005E0860
{
public:
	tObject_005E0860() {}
	~tObject_005E0860() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object) { PoolFree_005E0860(object); }
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();

private:
	std::vector<int> items;   // +0x54
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005E0860<0>;
// submitted: 68656c6c; model claude-opus-5-6
