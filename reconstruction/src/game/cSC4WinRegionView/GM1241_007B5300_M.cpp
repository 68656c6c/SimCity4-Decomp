// @place 007B5300 ??_G?$tObject_007B5300@$0A@@@QAEPAXI@Z
class cIUnknown_007B5300
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_007B5300
{
	tAutoPtr_007B5300() : object(0) {}
	~tAutoPtr_007B5300() { if (object) object->Release(); }
	tAutoPtr_007B5300 &operator=(cIUnknown_007B5300 *other)
	{
		cIUnknown_007B5300 *old = object;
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
	cIUnknown_007B5300 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_007B5300
{
public:
	cRZUnknown_007B5300();
	~cRZUnknown_007B5300();
	virtual void UnknownMethod();

private:
	int refCount;
};

class __declspec(novtable) cInterfaceA_007B5300
{
public:
	virtual void MethodA();
};

struct tMember_007B5300
{
	~tMember_007B5300();   // 0x007B3BD0
	char data[0x34];
};

template <int N> class tObject_007B5300 : public cInterfaceA_007B5300, public cRZUnknown_007B5300
{
public:
	tObject_007B5300() {}
	~tObject_007B5300() {}
	void DeleteSelf() { delete this; }   // our helper, not in the original: the destructor is in no vtable, so only a delete makes the compiler generate this function
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	tMember_007B5300 member;       // +0x0c
	tAutoPtr_007B5300 reference;   // +0x40
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_007B5300<0>;
// submitted: 68656c6c; model claude-opus-5-6
