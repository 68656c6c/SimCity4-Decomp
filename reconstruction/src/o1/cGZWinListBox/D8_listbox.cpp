// flags: o1
#define AT(t, p, o) (*(t *)((char *)(p) + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R> struct VT0 : Fill<O / 4> { virtual R s() = 0; };
template <int O, class R, class A> struct VT1 : Fill<O / 4> { virtual R s(A) = 0; };
template <int O, class R, class A, class B> struct VT2 : Fill<O / 4> { virtual R s(A, B) = 0; };
template <int O, class R, class A, class B, class C> struct VT3 : Fill<O / 4> { virtual R s(A, B, C) = 0; };
template <int O, class R, class A, class B, class C, class D> struct VT4 : Fill<O / 4> { virtual R s(A, B, C, D) = 0; };
template <int O, class R, class A, class B, class C, class D, class E> struct VT5 : Fill<O / 4> { virtual R s(A, B, C, D, E) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F> struct VT6 : Fill<O / 4> { virtual R s(A, B, C, D, E, F) = 0; };
template <int O, class R> __forceinline R vcall(void *o) { return ((VT0<O, R> *)o)->s(); }
template <int O, class R, class A> __forceinline R vcall(void *o, A a) { return ((VT1<O, R, A> *)o)->s(a); }
template <int O, class R, class A, class B> __forceinline R vcall(void *o, A a, B b) { return ((VT2<O, R, A, B> *)o)->s(a, b); }
template <int O, class R, class A, class B, class C> __forceinline R vcall(void *o, A a, B b, C c) { return ((VT3<O, R, A, B, C> *)o)->s(a, b, c); }
template <int O, class R, class A, class B, class C, class D> __forceinline R vcall(void *o, A a, B b, C c, D d) { return ((VT4<O, R, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R, class A, class B, class C, class D, class E> __forceinline R vcall(void *o, A a, B b, C c, D d, E e) { return ((VT5<O, R, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R, class A, class B, class C, class D, class E, class F> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f) { return ((VT6<O, R, A, B, C, D, E, F> *)o)->s(a, b, c, d, e, f); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> struct VT7 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> struct VT8 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> struct VT9 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g) { return ((VT7<O, R, A, B, C, D, E, F, G> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h) { return ((VT8<O, R, A, B, C, D, E, F, G, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i) { return ((VT9<O, R, A, B, C, D, E, F, G, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> struct VT10 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> struct VT11 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J, K) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j) { return ((VT10<O, R, A, B, C, D, E, F, G, H, I, J> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j, K k) { return ((VT11<O, R, A, B, C, D, E, F, G, H, I, J, K> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }

void *RZGetBtnWinMgrX();   // 0x00913C46
struct ListX
{
	bool GZOnMouseUpL(int x, int z, unsigned flags);
	bool GZOnMouseMove(int x, int z, unsigned flags);
	bool HasCapture();   // 0x0099BE0A
	void ReleaseCapture();   // 0x0099BE1E
	void CaptureMouse();   // 0x0099BDFE
	void *Child92AE();   // 0x009C92AE
	char unknown_0x00[0xf8]; int field_0xf8; char unknown_0xfc[0x4]; int field_0x100; int field_0x104; char unknown_0x108[0x7];
	char field_0x10f; char unknown_0x110[0xc]; char field_0x11c; char unknown_0x11d[0x3]; int field_0x120; char unknown_0x124[0xb];
	signed char field_0x12f; char unknown_0x130[0x31]; char field_0x161;
};
struct MsgX { int type; int x; int z; int flags; };


#pragma code_seg(".text$009C9623")
bool ListX::GZOnMouseUpL(int x, int z, unsigned flags)
{
	if (HasCapture())
	{
		if (field_0x10f)
		{
			if (field_0x161 != 0 || vcall<0x1e4, bool>(this, x, z))
			{
				void *child = Child92AE();
				if (child)
				{
					int px = x;
					int pz = z;
					void *win = vcall<0xc, void *>(child);
					vcall<0xf4, void>(this, win, &px, &pz);
					if (field_0x161 != 0 || (px >= 0 && pz >= 0 && px < vcall<0xa4, int>(win) && pz < vcall<0xa8, int>(win)))
					{
						MsgX m;
						m.x = px;
						m.z = pz;
						m.type = 0xa;
						m.flags = flags;
						bool r;
						if (field_0x161)
							vcall<0x74, void>(RZGetBtnWinMgrX(), win);
						r = vcall<0xc, bool>(win, &m);
						field_0x161 = vcall<0x70, void *>(RZGetBtnWinMgrX()) != win;
						CaptureMouse();
						return r;
					}
				}
			}
		}
		if (!field_0x10f)
			ReleaseCapture();
		if (field_0x11c)
		{
			vcall<0x294, void>(this);
			field_0x120 = -1;
			field_0x11c = 0;
		}
	}
	return true;
}

#pragma code_seg(".text$009C9769")
bool ListX::GZOnMouseMove(int x, int z, unsigned flags)
{
	if (HasCapture() && field_0x10f)
	{
		if (field_0x161 != 0 || vcall<0x1e4, bool>(this, x, z))
		{
			void *child = Child92AE();
			if (child)
			{
				int px = x;
				int pz = z;
				void *win = vcall<0xc, void *>(child);
				vcall<0xf4, void>(this, win, &px, &pz);
				if (field_0x161 != 0 || (px >= 0 && pz >= 0 && px < vcall<0xa4, int>(win) && pz < vcall<0xa8, int>(win)))
				{
					MsgX m;
					if (field_0x161)
						vcall<0x74, void>(RZGetBtnWinMgrX(), win);
					m.x = px;
					m.z = pz;
					m.flags = flags;
					m.type = 0xd;
					bool r = vcall<0xc, bool>(win, &m);
					field_0x161 = vcall<0x70, void *>(RZGetBtnWinMgrX()) == win;
					CaptureMouse();
					return r;
				}
			}
			int dx = (z - field_0x12f) / field_0x104 + field_0x100;
			if (field_0xf8 != dx)
			{
				void *sec = (char *)this + 0xd8;
				if (dx < vcall<0x78, int>(sec))
					vcall<0x28, void>(sec, dx, 0);
			}
		}
	}
	return true;
}

#pragma code_seg()
