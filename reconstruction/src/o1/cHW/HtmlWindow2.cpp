// flags: o1
// More cHW (HTML window) methods; this-relative offsets are those of the original object (names inferred).
typedef unsigned int uint32_t;

#define VT(p) (*(void ***)(p))
template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};
template<int N, class R> struct V0 : Fill<N> { virtual R m() = 0; };
template<int N, class R, class A, class B> struct V2 : Fill<N> { virtual R m(A, B) = 0; };

__forceinline void RelPtr(void *&p)
{
	if (p)
	{
		((V0<2, void> *)p)->m();
		p = 0;
	}
}

struct Obj9
{
	bool IsInitialized();   // 0x0099BC31
};
struct cGZWinLineInput
{
	bool IsMouseCaptured();   // 0x0099BE0A
};
struct cGZWinB
{
	bool Shutdown();   // 0x0099D2FE
};

class cHW
{
public:
	virtual void s0();
	bool Shutdown();
	bool GZOnMouseWheel(int a, int b, int c, int delta);
	char unknown_0x04[0x144]; void *field_0x148; char unknown_0x14c[0x18]; void *field_0x164; void *field_0x168; char unknown_0x16c[0x14];
	uint32_t field_0x180; char unknown_0x184[0x20]; void *field_0x1a4; void *field_0x1a8; void *field_0x1ac; void *field_0x1b0;
	char unknown_0x1b4[0x24]; void *field_0x1d8; char unknown_0x1dc[0x284]; void *field_0x460;
};

#pragma code_seg(".text$008FA329")
bool cHW::Shutdown()
{
	if (((Obj9 *)this)->IsInitialized())
	{
	void *p = (char *)this + 0xd8;
	((V0<0x60 / 4, void> *)p)->m();
	p = (char *)this + 0x1dc;
	((V0<0x1c / 4, void> *)p)->m();
	RelPtr(field_0x1d8);
	RelPtr(field_0x460);
	RelPtr(field_0x164);
	RelPtr(field_0x168);
	RelPtr(field_0x148);
	RelPtr(field_0x1a4);
	RelPtr(field_0x1a8);
	RelPtr(field_0x1ac);
	RelPtr(field_0x1b0);
	return ((cGZWinB *)this)->Shutdown();
	}
	return true;
}

#pragma code_seg(".text$008FA4EE")
bool cHW::GZOnMouseWheel(int a, int b, int c, int delta)
{
	if (!((cGZWinLineInput *)this)->IsMouseCaptured())
	{
		uint32_t f = field_0x180 | 0x10;
		if (delta > 0)
		{
			for (int n = delta / 100; n > 0; n--)
				((V2<0x208 / 4, void, int, int> *)this)->m(0x26, 0);
		}
		else if (delta < 0)
		{
			for (int n = delta / -100; n > 0; n--)
				((V2<0x208 / 4, void, int, int> *)this)->m(0x28, 0);
		}
		field_0x180 = f;
	}
	return true;
}
#pragma code_seg()
