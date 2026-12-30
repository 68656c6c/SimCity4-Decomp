// @place 00662100 ??_G?$tObject_00662100@$0A@@@UAEPAXI@Z
class cIUnknown_00662100
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00662100
{
	tAutoPtr_00662100() : object(0) {}
	~tAutoPtr_00662100() { if (object) object->Release(); }
	tAutoPtr_00662100 &operator=(cIUnknown_00662100 *other)
	{
		cIUnknown_00662100 *old = object;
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
	cIUnknown_00662100 *object;
};

class __declspec(novtable) cInterfaceB_00662100
{
public:
	virtual void MethodB();
};

struct tPart_00662100
{
	tPart_00662100();
	~tPart_00662100();   // 0x00456A20
	int data;
};

class cInputControl_00662100
{
public:
	~cInputControl_00662100();   // 0x005FAFC0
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
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();

private:
	int unknown[9];
};

template <int N> class tObject_00662100 : public cInputControl_00662100, public cInterfaceB_00662100
{
public:
	tObject_00662100() {}
	virtual ~tObject_00662100() {}   // +0x68
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodB();

private:
	int unknown2c[5];
	tAutoPtr_00662100 f40;
	tPart_00662100 part;     // +0x44
	tAutoPtr_00662100 f48;
	tAutoPtr_00662100 f4c;
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_00662100<0>;
// submitted: 68656c6c; model claude-opus-5-6
