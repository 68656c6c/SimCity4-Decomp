// @place 005FF3E0 ??_G?$tObject_005FF3E0@$0A@@@UAEPAXI@Z
class cIUnknown_005FF3E0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_005FF3E0
{
	tAutoPtr_005FF3E0() : object(0) {}
	~tAutoPtr_005FF3E0() { if (object) object->Release(); }
	tAutoPtr_005FF3E0 &operator=(cIUnknown_005FF3E0 *other)
	{
		cIUnknown_005FF3E0 *old = object;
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
	cIUnknown_005FF3E0 *object;
};

class __declspec(novtable) cInterfaceB_005FF3E0
{
public:
	virtual void MethodB();
};

struct tPart_005FF3E0
{
	tPart_005FF3E0();
	~tPart_005FF3E0();   // 0x005FF0C0
	int data[3];
};

class cBase_005FF3E0
{
public:
	cBase_005FF3E0() {}
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual ~cBase_005FF3E0() {}   // +0x58
	int unknown04;
	tPart_005FF3E0 part;           // +0x08
};

template <int N> class tObject_005FF3E0 : public cBase_005FF3E0, public cInterfaceB_005FF3E0
{
public:
	tObject_005FF3E0() {}
	virtual ~tObject_005FF3E0() {}
	static void operator delete(void *object);   // 0x005E5620
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void MethodB();

private:
	tAutoPtr_005FF3E0 reference;   // +0x18
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005FF3E0<0>;
// submitted: 68656c6c; model claude-opus-5-6
