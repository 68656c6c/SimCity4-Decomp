// flags: o1
// f36: IME text edit window class family 0x995043-0x9960ED (raw vptr stores, stand-in structs).
typedef unsigned int uint32_t;

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
#define VS(N, R, ARGS) struct VS##N : Fill<N> { virtual R s##N ARGS = 0; };

void __cdecl operator delete[](void *);
void RZSTLFree(void *);
extern "C" void *__stdcall ImmGetContext(void *);
extern "C" int __stdcall ImmNotifyIME(void *, uint32_t, uint32_t, uint32_t);
extern "C" int __stdcall ImmReleaseContext(void *, void *);
extern "C" int __stdcall ImmSetCompositionStringW(void *, uint32_t, const void *, uint32_t, const void *, uint32_t);
VS(10, bool, ())
VS(14, bool, ())

struct Msg { uint32_t id; };
struct Obj
{
	void f995043();
	Obj *f9952EF(uint32_t);
	bool DoMessage(Msg *);
	void f9958F0(uint32_t);
	void f995869(uint32_t, uint32_t *);
	void f995B8F();
	void f995BA9();
	Obj *f995CC2();
	Obj *f995D21(uint32_t);
	void f995DFC();
	bool f995EEE(bool);
	bool f995F41(const void *, uint32_t);
	bool f995F92(bool);
	Obj *f9960ED(uint32_t);
	void dtorX();
	void c9953c3();
	void c993e26();
	void c9954a6();
	void c993e5f();
	void d9965ee();
	void d99524e();
	void dtorSS();
	void ctorSS(uint32_t, int);
	void c99526f();
	void c995c3c();
	void f995B24(const void *, uint32_t);
	uint32_t field_0x00; uint32_t field_0x04; uint32_t field_0x08; char unknown_0x0c[0x4]; char field_0x10; char unknown_0x11[0xb];
	void *field_0x1c; char unknown_0x20[0x70]; uint32_t field_0x90; char unknown_0x94[0x4]; void *field_0x98;
};

#pragma code_seg(".text$009952EF")
Obj *Obj::f9952EF(uint32_t flags)
{
	f995043();
	if (flags & 1)
		operator delete[](this);
	return this;
}
#pragma code_seg(".text$009958A7")
bool Obj::DoMessage(Msg *m)
{
	switch (m->id)
	{
	case 0x2ac44c0e:
		((Obj *)((char *)this - 4))->c9953c3();
		break;
	case 0x2ac44c11:
		((Obj *)((char *)this - 4))->c993e26();
		break;
	case 0x2ac44ed1:
		((Obj *)((char *)this - 4))->c9954a6();
		break;
	case 0x2ac44ed4:
		((Obj *)((char *)this - 4))->c993e5f();
		break;
	}
	return true;
}
#pragma code_seg(".text$009958F0")
void Obj::f9958F0(uint32_t n)
{
	uint32_t z = 0;
	f995869(n, &z);
}
#pragma code_seg(".text$00995B8F")
void Obj::f995B8F()
{
	if (field_0x1c) RZSTLFree(field_0x1c);
	((Obj *)&field_0x10)->d9965ee();
}
#pragma code_seg(".text$00995D21")
Obj *Obj::f995D21(uint32_t flags)
{
	f995BA9();
	if (flags & 1)
		operator delete[](this);
	return this;
}
#pragma code_seg(".text$00995DFC")
void Obj::f995DFC()
{
	field_0x00 = 0xadc018;
	field_0x04 = 0xadbfe0;
	field_0x08 = 0xadbfc8;
	field_0x90 = 0xadbfb8;
	*(Obj **)0xbac004 = 0;
	f995BA9();
}
#pragma code_seg(".text$00995EEE")
bool Obj::f995EEE(bool a)
{
	if (a != ((VS10 *)this)->s10() && !a)
	{
		void *c = ImmGetContext(field_0x98);
		if (c)
		{
			int r = ImmNotifyIME(c, 0x15, 4, 0);
			ImmReleaseContext(field_0x98, c);
			return r != 0;
		}
	}
	return true;
}
#pragma code_seg(".text$00995F41")
bool Obj::f995F41(const void *s, uint32_t n)
{
	if (field_0x98)
	{
		void *c = ImmGetContext(field_0x98);
		if (ImmSetCompositionStringW(c, 9, s, n * 2, 0, 0))
		{
			f995B24(s, n);
			return true;
		}
	}
	return false;
}
#pragma code_seg(".text$009960ED")
Obj *Obj::f9960ED(uint32_t flags)
{
	field_0x00 = 0xadbf80;
	if (flags & 1)
		operator delete[](this);
	return this;
}
#pragma code_seg()
