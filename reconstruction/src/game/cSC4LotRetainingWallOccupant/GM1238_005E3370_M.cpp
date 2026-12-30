// @place 005E3370 ??_G?$tObject_005E3370@$0A@@@QAEPAXI@Z
class cIUnknown_005E3370
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_005E3370
{
	tAutoPtr_005E3370() : object(0) {}
	~tAutoPtr_005E3370() { if (object) object->Release(); }
	tAutoPtr_005E3370 &operator=(cIUnknown_005E3370 *other)
	{
		cIUnknown_005E3370 *old = object;
		if (other != old)
		{
			if (other)
				other->AddRef();
			object = other;
			if (old)
				old->Release();
		}
		return *this;
	}
	cIUnknown_005E3370 *object;
};

class __declspec(novtable) cInterfaceA_005E3370
{
public:
	virtual void MethodA();
};

class __declspec(novtable) cInterfaceB_005E3370
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cInterfaceC_005E3370
{
public:
	virtual void MethodC();
};

class __declspec(novtable) cInterfaceD_005E3370
{
public:
	virtual void MethodD();
};

class __declspec(novtable) cInterfaceE_005E3370
{
public:
	virtual void MethodE();
};

// an 8 KB block of the pool the objects are allocated from
struct tPoolBlock_005E3370
{
	int unknown[2];
	void *firstFree;   // +0x08
	int usedCount;     // +0x0c, with a flag in bit 30
};

class cPool_005E3370
{
public:
	void OnBlockEmpty(tPoolBlock_005E3370 *block);       // 0x0090D031
	void OnBlockAvailable(tPoolBlock_005E3370 *block);   // 0x0090CFF9
};

extern cPool_005E3370 gPool_005E3370;

inline void PoolFree_005E3370(void *object)
{
	tPoolBlock_005E3370 *block = (tPoolBlock_005E3370 *)((unsigned)object & 0xffffe000);
	*(void **)object = block->firstFree;
	block->firstFree = object;
	int count = block->usedCount - 1;
	block->usedCount = count;
	if (count == 0)
		gPool_005E3370.OnBlockEmpty(block);
	else if (count == 0x40000038)
		gPool_005E3370.OnBlockAvailable(block);
}

struct tBase1_005E3370 : public cInterfaceB_005E3370, public cInterfaceC_005E3370, public cInterfaceD_005E3370 { int data[4]; };
struct tBase_005E3370 : public tBase1_005E3370, public cInterfaceE_005E3370
{
	~tBase_005E3370();   // 0x005E8C40
	int data[6];
};

template <int N> class tObject_005E3370 : public cInterfaceA_005E3370, public tBase_005E3370
{
public:
	tObject_005E3370() {}
	~tObject_005E3370() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object) { PoolFree_005E3370(object); }
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();

private:
	tAutoPtr_005E3370 reference;   // +0x3c
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005E3370<0>;
// submitted: 68656c6c; model claude-opus-5-6
