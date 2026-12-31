// @place 0078D080 ??_G?$tObject_0078D080@$0A@@@UAEPAXI@Z
class cIUnknown_0078D080
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0078D080
{
	tAutoPtr_0078D080() : object(0) {}
	~tAutoPtr_0078D080() { if (object) object->Release(); }
	tAutoPtr_0078D080 &operator=(cIUnknown_0078D080 *other)
	{
		cIUnknown_0078D080 *old = object;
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
	cIUnknown_0078D080 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_0078D080
{
public:
	cRZUnknown_0078D080();
	virtual ~cRZUnknown_0078D080();   // slot 0
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_0078D080
{
public:
	virtual void MethodA();
};

template <int N> class tObject_0078D080 : public cRZUnknown_0078D080, public cInterfaceA_0078D080
{
public:
	tObject_0078D080() {}
	virtual ~tObject_0078D080() {}
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tAutoPtr_0078D080 reference;   // +0x0c
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_0078D080<0>;
// submitted: 68656c6c; model claude-opus-5-6
