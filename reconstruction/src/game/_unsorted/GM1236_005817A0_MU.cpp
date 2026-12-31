// @place 005817A0 ??_G?$tObject_005817A0@$0A@@@QAEPAXI@Z
class cIUnknown_005817A0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_005817A0
{
	tAutoPtr_005817A0() : object(0) {}
	~tAutoPtr_005817A0() { if (object) object->Release(); }
	tAutoPtr_005817A0 &operator=(cIUnknown_005817A0 *other)
	{
		cIUnknown_005817A0 *old = object;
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
	cIUnknown_005817A0 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_005817A0
{
public:
	cRZUnknown_005817A0();
	~cRZUnknown_005817A0();
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_005817A0
{
public:
	virtual void MethodA();
};

class cIShutdown_005817A0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Shutdown();   // +0x14
};

struct tShutdownPtr_005817A0
{
	~tShutdownPtr_005817A0() { if (object) object->Shutdown(); }
	cIShutdown_005817A0 *object;
};

template <int N> class tObject_005817A0 : public cInterfaceA_005817A0, public cRZUnknown_005817A0
{
public:
	tObject_005817A0() {}
	~tObject_005817A0() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tShutdownPtr_005817A0 child;    // +0x0c
	tAutoPtr_005817A0 reference;   // +0x10
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005817A0<0>;
// submitted: 68656c6c; model claude-opus-5-6
