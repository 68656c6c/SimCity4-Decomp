// flags: o1
// f36: cGZWin family helpers (0x99B9AC, 0x99BA3E).
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
#define VS(N, R, ARGS) struct VS##N : Fill<N> { virtual R s##N ARGS = 0; };

struct W;
typedef bool (__cdecl *CB)(int, int, W *, void *);
bool __cdecl add_delayedplot_windows(int, int, W *, void *);
VS(71, bool, ())
VS(67, bool, (uint32_t))
VS(68, void, (uint32_t, int))
VS(32, void, (uint32_t, CB, void *))
VS(7, void, (uint32_t))
struct VS7w : Fill<7> { virtual void s7(W *) = 0; };
VS(6, bool, (uint32_t))
VS(26, bool, (int *))
VS(20, void, (int, void *, int))
struct W : Fill<0> {};
struct P7 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void s7(W *) = 0; };

#pragma code_seg(".text$0099B9AC")
bool __cdecl add_delayedplot_windows(int, int, W *w, void *p)
{
	if (((VS71 *)w)->s71())
	{
		if (((VS67 *)w)->s67(0x8000000))
		{
			((VS68 *)w)->s68(0x4000000, 1);
			((P7 *)p)->s7(w);
		}
		else
			((VS32 *)w)->s32(0x22ba0121, add_delayedplot_windows, p);
	}
	return true;
}
struct Obj
{
	bool fill_private_buffer_with_transparent_color();
	char unknown_0x00[0x24]; char field_0x24; char unknown_0x25[0x3f]; void *field_0x64;
};
#pragma code_seg(".text$0099BA3E")
bool Obj::fill_private_buffer_with_transparent_color()
{
	if (!field_0x64)
		return false;
	bool r = ((VS6 *)field_0x64)->s6(0x8001);
	if (r)
	{
		int x;
		if (((VS26 *)field_0x64)->s26(&x))
			((VS20 *)field_0x64)->s20(x, &field_0x24, 0);
		((VS7 *)field_0x64)->s7(0x8001);
		r = true;
	}
	return r;
}
#pragma code_seg()
