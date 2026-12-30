// @place 0043D590 ??_G?$tObject_0043D590@$0A@@@UAEPAXI@Z
class cIUnknown_0043D590
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0043D590
{
	tAutoPtr_0043D590() : object(0) {}
	~tAutoPtr_0043D590() { if (object) object->Release(); }
	tAutoPtr_0043D590 &operator=(cIUnknown_0043D590 *other)
	{
		cIUnknown_0043D590 *old = object;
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
	cIUnknown_0043D590 *object;
};

class __declspec(novtable) cInterfaceA_0043D590
{
public:
	virtual void MethodA();
	virtual void Slot1();
	virtual void Slot2();
};

class __declspec(novtable) cInterfaceB_0043D590
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cInterfaceC_0043D590
{
public:
	virtual void MethodC();
};

class __declspec(novtable) cInterfaceD_0043D590
{
public:
	virtual void MethodD();
};

class __declspec(novtable) cInterfaceE_0043D590
{
public:
	virtual void MethodE();
};

class __declspec(novtable) cInterfaceF_0043D590
{
public:
	virtual void MethodF();
};

// the base class, 0x2c0 bytes with six vtables
struct tBase1_0043D590 : public cInterfaceA_0043D590 { int data[1]; };
struct tBase2_0043D590 : public tBase1_0043D590, public cInterfaceB_0043D590, public cInterfaceC_0043D590, public cInterfaceD_0043D590 { int data[0x29]; };
struct tBase3_0043D590 : public tBase2_0043D590, public cInterfaceE_0043D590 { int data[0x7f]; };
struct tBase_0043D590 : public tBase3_0043D590, public cInterfaceF_0043D590
{
	~tBase_0043D590();   // 0x00429D90
	int data[1];
};

template <int N> class tObject_0043D590 : public tBase_0043D590
{
public:
	tObject_0043D590() {}
	virtual ~tObject_0043D590() {}
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();
	virtual void MethodF();

private:
	tAutoPtr_0043D590 reference;   // +0x2c0
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_0043D590<0>;
// submitted: 68656c6c; model claude-opus-5-6
