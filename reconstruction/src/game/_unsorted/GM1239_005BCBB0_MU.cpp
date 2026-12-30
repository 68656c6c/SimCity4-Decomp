// @place 005BCBB0 ??_G?$tObject_005BCBB0@$0A@@@QAEPAXI@Z
// reference counting base, 8 bytes
class cRZUnknown_005BCBB0
{
public:
	cRZUnknown_005BCBB0();
	~cRZUnknown_005BCBB0();
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_005BCBB0
{
public:
	virtual void MethodA();
};

class cIShutdown_005BCBB0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Shutdown();   // +0x14
};

struct tShutdownPtr_005BCBB0
{
	~tShutdownPtr_005BCBB0() { if (object) object->Shutdown(); }
	cIShutdown_005BCBB0 *object;
};

template <int N> class tObject_005BCBB0 : public cInterfaceA_005BCBB0, public cRZUnknown_005BCBB0
{
public:
	tObject_005BCBB0() {}
	~tObject_005BCBB0() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tShutdownPtr_005BCBB0 child;   // +0x0c
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005BCBB0<0>;
// submitted: 68656c6c; model claude-opus-5-6
