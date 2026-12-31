// @place 00991E00 ??_G?$tObject_00991E00@$0A@@@UAEPAXI@Z
// A window-surface object (names inferred): base 0x4C bytes (constructor 0x008272E0), a second base at +0x4C
// (vtable 0x00ADB388) carrying the "initialised" flag at +0x50.
class cIUnknown_00991E00
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00991E00
{
	tAutoPtr_00991E00() : object(0) {}
	~tAutoPtr_00991E00() { if (object) object->Release(); }
	tAutoPtr_00991E00 &operator=(cIUnknown_00991E00 *other)
	{
		cIUnknown_00991E00 *old = object;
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
	cIUnknown_00991E00 *object;
};

class __declspec(novtable) cInterfaceA_00991E00
{
public:
	virtual void MethodA();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual void Slot22();
	virtual void Slot23();
	virtual void Slot24();
	virtual void Slot25();
	virtual void Slot26();
	virtual void Slot27();
	virtual void Slot28();
	virtual void Slot29();
	virtual void Slot30();
	virtual void Slot31();
	virtual void Slot32();
	virtual void Slot33();
	virtual void Slot34();
	virtual void Slot35();
	virtual void Slot36();
	virtual void Slot37();
	virtual void Slot38();
	virtual void Slot39();
};

class __declspec(novtable) cInterfaceB_00991E00
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cInterfaceC_00991E00
{
public:
	virtual void MethodC();
};

struct tBase_00991E00 : public cInterfaceA_00991E00, public cInterfaceB_00991E00
{
	~tBase_00991E00();   // 0x00826880
	int data[0x11];
};

template <int N> class tObject_00991E00 : public tBase_00991E00, public cInterfaceC_00991E00
{
public:
	tObject_00991E00() {}
	virtual ~tObject_00991E00() {}
	static void operator delete(void *object);   // 0x005E5620
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	int unknown[13];
	tAutoPtr_00991E00 reference;   // +0x84
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_00991E00<0>;
// submitted: 68656c6c; model claude-opus-5-6
