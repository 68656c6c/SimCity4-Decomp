// flags: o1
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src);   // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();
	void MakeUpper();   // 0x0090EB8E
	void Trim();   // 0x0090E8A6
	bool BeginsWith(const char *p, uint32_t n);   // 0x0090E443
	cRZString SplitToken(const char *delim);   // 0x0090E98C
	cRZString Right(uint32_t count) const;   // 0x0090F4B3
	cRZString Mid(uint32_t pos, uint32_t count) const;   // 0x0090EA57

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx4 {};
template <int N> struct Fill4 : Fill4<N - 1> { virtual void f(Idx4<N>) = 0; };
template <> struct Fill4<0> {};

// ---- vcall helpers (work/d7/prelude.txt) ----
#define VF(t, o) (*(t *)((char *)this + (o)))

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


#define AT(t, p, o) (*(t *)((char *)(p) + (o)))
void RZStringToStd(cRZString *in, std::string *out);   // 0x90F31B (cdecl)

#pragma code_seg()

struct cRZFileD4 { cRZFileD4(); ~cRZFileD4(); void SetPath(const cRZString &p); bool Open(unsigned a, unsigned b, unsigned c); int Length(); bool Read(void *p, unsigned n); bool Close(); char pad_0xad[0x80]; };   // 0x918B96 / 0x918C70 / 0x919474
struct cURL2c { cRZString *Get(); cRZString &F8238D0(); };   // 0x8216C0 / 0x8238D0
void NormPath823310(cRZString *a, cRZString *b);   // cdecl
int F91A93D(cRZString *a, cRZString *b, bool c);   // cdecl (f104PathA)
bool RZFileExists(const cRZString &p);   // cdecl 0x919E96
extern "C" long __cdecl time(long *);
struct sElemC2 { char b[0x50]; sElemC2(); ~sElemC2(); };

struct cBackend2
{
	int Request(cURL2c *url, void *req, int mode, int extra);
	char pad_0xad[0x80];
};

#pragma code_seg(".text$008F84EA")
int cBackend2::Request(cURL2c *url, void *req, int mode, int extra)
{
	int result = 0;
	bool ok = false;
	cRZString path(url->F8238D0(), 0, (unsigned)-1);
	cRZFileD4 f;
	sElemC2 e;
	if (req) {
		void *cs = &FLD(char, 0x30);
		vcall<4, void>(cs);
		AT(int, &e, 0) = ++FLD(int, 0x2c);
		vcall<8, void>(cs);
		AT(int, &e, 4) = 0;
		*(cRZString *)((char *)&e + 8) = *url->Get();
		AT(int, &e, 0x1c) = 0;
		AT(int, &e, 0x20) = time(0);
		AT(void *, &e, 0x48) = req;
		AT(int, &e, 0x4c) = extra;
		AT(int, &e, 0x24) = 0;
		AT(int, &e, 0x28) = mode;
		AT(char, &e, 0x2c) = 0;
		AT(int, &e, 0x3c) = 0;
		AT(int, &e, 0x40) = 0;
		AT(int, &e, 0x44) = 0;
		NormPath823310(&path, &path);
		bool exists = RZFileExists(path);
		if (!exists) {
			F91A93D(&path, &path, true);
			exists = RZFileExists(path);
		}
		if (exists) {
			f.SetPath(path);
			if (mode <= 1) {
				if (f.Open(1, 2, 1)) {
					unsigned len = f.Length();
					if (mode != 0 && len >= 0x7a120) mode = 3;
					else {
						AT(std::string, &e, 0x30).resize(len, 0);
						ok = f.Read((void *)AT(std::string, &e, 0x30).data(), len);
						AT(char, &e, 0x2c) = 0;
						result = AT(int, &e, 0);
					}
					f.Close();
				} else mode = 3;
			}
			if (mode >= 2) {
				RZStringToStd(&path, &AT(std::string, &e, 0x30));
				AT(char, &e, 0x2c) = 1;
				result = AT(int, &e, 0);
				ok = true;
			}
			if (ok) {
				AT(int, &e, 0x1c) = 1;
				AT(int, &e, 0x24) = 0x64;
			} else {
				AT(int, &e, 0x1c) = 0;
				AT(int, &e, 0x24) = 0;
			}
		} else {
			AT(int, &e, 0x1c) = 0;
			AT(int, &e, 0x24) = 0;
		}
		vcall<0x3c, void>(this, req, &e);
		vcall<8, void>(req);
	}
	return result;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGZWWWSystem/D4_req.cpp
