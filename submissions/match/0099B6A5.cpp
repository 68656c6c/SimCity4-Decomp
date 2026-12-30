// flags: o1
class cIUnknown_0099B6A5
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0099B6A5
{
	tAutoPtr_0099B6A5() : object(0) {}
	~tAutoPtr_0099B6A5() { if (object) object->Release(); }
	tAutoPtr_0099B6A5 &operator=(cIUnknown_0099B6A5 *other)
	{
		cIUnknown_0099B6A5 *old = object;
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
	cIUnknown_0099B6A5 *object;
};

class cWindowBase_0099B6A5
{
public:
	cWindowBase_0099B6A5();
	virtual void WindowMethod();

private:
	int data[0x35];
};

class cWinGenPart_0099B6A5
{
public:
	virtual void PartMethod();
	bool SetFlag(unsigned flag, bool on);   // 0x0099B5BF
};

struct tCursor_0099B6A5
{
	tCursor_0099B6A5();
	int value;
};

class cWinGen_0099B6A5 : public cWindowBase_0099B6A5, public cWinGenPart_0099B6A5
{
public:
	cWinGen_0099B6A5();
	virtual void WindowMethod();
	virtual void PartMethod();

private:
	int fdc, fe0, fe4, fe8, fec, ff0, ff4, ff8;
	int unknownfc[4];
	int f10c, f110;
	char f114, f115;
	tAutoPtr_0099B6A5 f118;
	tCursor_0099B6A5 cursor;   // +0x11c
};

#pragma code_seg(".text$0099B6A5")
cWinGen_0099B6A5::cWinGen_0099B6A5()
	: fdc(0), fe0(0), fe4(0), fe8(0), fec(0), ff0(0), ff4(2), ff8(0),
	  f10c(0), f110(0), f114(4), f115(4)
{
	SetFlag(0x10, true);
	SetFlag(4, true);
	SetFlag(1, true);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cGZWinGen/D38_Fn99B6A5.cpp
// replaces-volatile: constructor of a class with real base classes and members
