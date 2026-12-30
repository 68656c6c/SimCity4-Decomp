// @place 005D8240 ??_G?$tObject_005D8240@$0A@@@UAEPAXI@Z
#include <string>
#include "cRZString.h"

class cIUnknown_005D8240
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_005D8240
{
	tAutoPtr_005D8240() : object(0) {}
	~tAutoPtr_005D8240() { if (object) object->Release(); }
	tAutoPtr_005D8240 &operator=(cIUnknown_005D8240 *other)
	{
		cIUnknown_005D8240 *old = object;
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
	cIUnknown_005D8240 *object;
};

class cText_005D8240
{
public:
	void Release();
};

struct tTextPtr_005D8240
{
	tTextPtr_005D8240() : object(0) {}
	~tTextPtr_005D8240() { if (object) object->Release(); }
	cText_005D8240 *object;
};

template <int N> class tObject_005D8240
{
public:
	tObject_005D8240() {}
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual ~tObject_005D8240() {}   // +0x20
	static void operator delete(void *object);   // 0x005E5620

private:
	cRZString name;         // +0x04
	int unknown18[6];
	tTextPtr_005D8240 text;        // +0x30
	int unknown34;
	tAutoPtr_005D8240 reference;   // +0x38
};

// the function is the scalar deleting destructor, which the compiler generates
template class tObject_005D8240<0>;
// submitted: 68656c6c; model claude-opus-5-6
