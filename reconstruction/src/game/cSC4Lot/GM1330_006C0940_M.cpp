typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


#include <list>
#include <algorithm>
struct I1330_6C0940 { virtual void q0(); virtual void AddRef(); virtual void Release(); };
template <class T> class R1330_6C0940
{
public:
	R1330_6C0940(T *q) : p(q) { if (p) p->AddRef(); }
	R1330_6C0940(const R1330_6C0940 &o) : p(o.p) { if (p) p->AddRef(); }
	~R1330_6C0940() { if (p) p->Release(); }
	T *p;
};
template <class T> inline bool operator==(const R1330_6C0940<T> &a, const R1330_6C0940<T> &b) { return a.p == b.p; }
struct L1330_6C0940;
struct J1330_6C0940 : I1330_6C0940 {
	virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
	virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
	virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
	virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25();
	virtual void Attach(L1330_6C0940 *o);
};
struct L1330_6C0940 {
	char unknown_0x00[0x1c];
	std::list<R1330_6C0940<J1330_6C0940> > l;
	void Add(J1330_6C0940 *p);
};
#pragma code_seg(".text$006C0940")
void L1330_6C0940::Add(J1330_6C0940 *p)
{
	if (std::find(l.begin(), l.end(), R1330_6C0940<J1330_6C0940>(p)) == l.end())
		l.push_back(R1330_6C0940<J1330_6C0940>(p));
	p->Attach(this);
}
#pragma code_seg()





