// @place 005BE740 ??_G?$tObject_005BE740@$0A@@@QAEPAXI@Z
class cIUnknown_005BE740
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_005BE740
{
	tAutoPtr_005BE740() : object(0) {}
	~tAutoPtr_005BE740() { if (object) object->Release(); }
	tAutoPtr_005BE740 &operator=(cIUnknown_005BE740 *other)
	{
		cIUnknown_005BE740 *old = object;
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
	cIUnknown_005BE740 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_005BE740
{
public:
	cRZUnknown_005BE740();
	~cRZUnknown_005BE740();
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_005BE740
{
public:
	virtual void MethodA();
};

class cIShutdown_005BE740
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Shutdown();   // +0x14
};

struct tShutdownPtr_005BE740
{
	~tShutdownPtr_005BE740() { if (object) object->Shutdown(); }
	cIShutdown_005BE740 *object;
};

template <int N> class tObject_005BE740 : public cInterfaceA_005BE740, public cRZUnknown_005BE740
{
public:
	tObject_005BE740() {}
	~tObject_005BE740() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tShutdownPtr_005BE740 child;    // +0x0c
	int unknown[7];
	tAutoPtr_005BE740 reference;   // +0x2c
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005BE740<0>;
// submitted: 68656c6c; model claude-opus-5-6
