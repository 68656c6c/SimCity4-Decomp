// f13: batch d (class with a GZWin-ish member object at +0xC4; factory for 0xE3094DC8).
namespace std { template <class T> inline const T &min(const T &a, const T &b) { return b < a ? b : a; } }
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

#include "cRZRect.h"

struct E18 { char b[0x18]; };
struct O74 : Fill<74> { virtual void s74(int, int, int, int) = 0; };
struct O40 : Fill<40> { virtual void s40(int) = 0; virtual bool s41() = 0; };
struct O3 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void s3(int, int, int) = 0; virtual void g4() = 0; virtual void s5(int, int, E18 *) = 0; };

class IQI
{
public:
	virtual bool QI(uint32_t, void **) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};
struct T920E0 { T920E0(); virtual bool QI(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); char pad_0x4[0xdc - 4]; };

struct Obj
{
	void fn992F10(const cRZRect *r);
	bool fn992F50();
	void HWDrawTriangleList(E18 *data, int n);
	void HWDrawQuadList(E18 *data, int n);
	char unknown_0x00[0x10]; int field_0x10; char unknown_0x14[0xb0]; void *field_0xc4; char unknown_0xc8[0xd]; uint8_t field_0xd5;
	char unknown_0xd6[0x1]; uint8_t field_0xd7;
};
struct Fac { bool CreateEngine(IQI *host, void **out); };

#pragma code_seg(".text$00992F10")
void Obj::fn992F10(const cRZRect *r)
{
	field_0xd5 = 1;
	((O74 *)field_0xc4)->s74(r->left, field_0x10 - r->bottom, r->right - r->left, r->bottom - r->top);
}

#pragma code_seg(".text$00992F50")
bool Obj::fn992F50()
{
	field_0xd5 = 1;
	((O40 *)field_0xc4)->s40(1);
	return ((O40 *)field_0xc4)->s41();
}

#pragma code_seg(".text$00993170")
void Obj::HWDrawTriangleList(E18 *data, int n)
{
	if (n > 0)
	{
		int c = 0x7fe;
		do
		{
			int k = std::min(n, c);
			((O3 *)field_0xc4)->s5(0xa, 0x18, data);
			((O3 *)field_0xc4)->s3(0, 0, k);
			data += k;
			n -= k;
		} while (n > 0);
	}
	field_0xd7 = 1;
}

#pragma code_seg(".text$009931F0")
void Obj::HWDrawQuadList(E18 *data, int n)
{
	if (n > 0)
	{
		int c = 0x800;
		do
		{
			int k = std::min(n, c);
			((O3 *)field_0xc4)->s5(0xa, 0x18, data);
			((O3 *)field_0xc4)->s3(6, 0, k);
			data += k;
			n -= k;
		} while (n > 0);
	}
	field_0xd7 = 1;
}

#pragma code_seg(".text$00993270")
bool Fac::CreateEngine(IQI *host, void **out)
{
	IQI *t = 0;
	if (host->QI(0xe3094dc8, (void **)&t))
	{
		T920E0 *o = new T920E0;
		*out = o;
		o->AddRef();
		if (t)
			t->Release();
		return true;
	}
	if (t)
		t->Release();
	return false;
}
#pragma code_seg()
