// flags: o1
// f36: window-class methods 0x999D43-0x99A361 (stand-in structs).
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
#define VS(N, R, ARGS) struct VS##N : Fill<N> { virtual R s##N ARGS = 0; };

struct R16 { int a, b, c, d; };

VS(41, int, ())
VS(42, int, ())
VS(48, void *, ())
VS(53, void, (int, int))
VS(51, void, (int, int, int, int, int, int, int, int, int))

struct cGZWinGen_0099A361
{
	bool f999D43();
	bool f99A043();
	void f99A0AF(int, int, int, int);
	bool GZOnMouseDownL(int, int, int);
	void b9cd1ff();
	void calc_user_area(int, int, R16 *);
	void calc_win_area(R16 *, R16 *);
	void f999BDD();
	int calc_size_mode(int, int);
	void SetAreaD(int, int, int, int);
	bool CaptureMouseD();
};

#pragma code_seg(".text$0099A361")
bool cGZWinGen_0099A361::GZOnMouseDownL(int x, int y, int)
{
	FLD(int, 0xe0) = calc_size_mode(x, y);
	if (FLD(int, 0xe0))
	{
		if (CaptureMouseD())
		{
			FLD(int, 0xa0) = x;
			FLD(int, 0xa4) = y;
		}
		else
			FLD(int, 0xe0) = 0;
	}
	return true;
}
#pragma code_seg()
