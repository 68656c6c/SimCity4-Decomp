// @place 0060AA50 ??_G?$tObject_0060AA50@$0A@@@QAEPAXI@Z
class cIUnknown_0060AA50
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0060AA50
{
	tAutoPtr_0060AA50() : object(0) {}
	~tAutoPtr_0060AA50() { if (object) object->Release(); }
	tAutoPtr_0060AA50 &operator=(cIUnknown_0060AA50 *other)
	{
		cIUnknown_0060AA50 *old = object;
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
	cIUnknown_0060AA50 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_0060AA50
{
public:
	cRZUnknown_0060AA50();
	~cRZUnknown_0060AA50();
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_0060AA50
{
public:
	virtual void MethodA();
};

template <int N> class tObject_0060AA50 : public cInterfaceA_0060AA50, public cRZUnknown_0060AA50
{
public:
	tObject_0060AA50() {}
	~tObject_0060AA50() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tAutoPtr_0060AA50 first;    // +0x0c
	tAutoPtr_0060AA50 second;   // +0x10
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_0060AA50<0>;
// submitted: 68656c6c; model claude-opus-5-6
