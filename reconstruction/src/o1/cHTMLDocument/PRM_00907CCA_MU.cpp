// flags: o1
// NM 00905CF0 cHtmlParserView_00907CCA::Step_00907CCA: orig 439 B, ours 431 B, 19 diff lines; S.size()/string refs reloaded vs cached; 8 B short
// NM 009056DA cHtmlParserView_00907CCA::ParseAttrs: orig 683 B, ours 660 B, 22 diff lines; name/value cRZString slot layout and null-checked string conversions
// NM 00907CCA cHtmlParserView_00907CCA::AddChild: orig 161 B, ours 161 B, 2 diff lines; only add esi,0x100 where the original has lea eax,[esi+0x100] (this must stay live after the call)
// NM 008FFAC2 cHtmlParserView_00907CCA::NextText: orig 314 B, ours 280 B, 28 diff lines; size cached in ebx where original reloads; 11% short
// NM 008FFF91 cHtmlParserView_00907CCA::ParseHttpHeader: orig 423 B, ours 384 B, 29 diff lines; loop/branch layout, 9% short
// NM 008FF8AB cHtmlParserView_00907CCA::Lookup: orig 454 B, ours 456 B, 16 diff lines; frame 0x40 vs 0x3c and ecx/edx swap in the tag-cache scan
// NM 00905AC5 cHtmlParserView_00907CCA::cHtmlParserView_00907CCA: orig 555 B, ours 557 B, 13 diff lines; member-init store order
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
	void MakeUpper_00907CCA();   // 0x0090EB8E
	void Trim_00907CCA();   // 0x0090E8A6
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

// ---- cHtmlParserView_00907CCA model (names inferred) ----
#define FLD_00907CCA(t, o) (*(t *)((char *)this + (o)))
struct sTagSetD4_00907CCA { char pad_0xad[13]; };
extern sTagSetD4_00907CCA gTS_B624A4, gTS_B624B8, gTS_B624C4, gTS_B624D0, gTS_B624DC, gTS_B624E8, gTS_B624F4, gTS_B62500, gTS_B6250C, gTS_B62518_00907CCA;
bool IsInTagSet_00907CCA(int tag, const sTagSetD4_00907CCA &set);   // 0x008FEE4A (cdecl)

class cHtmlItem_00907CCA
{
public:
	virtual ~cHtmlItem_00907CCA();
	char body[0x24];
};
class cHtmlSink_00907CCA
{
public:
	virtual ~cHtmlSink_00907CCA();
	virtual void Add(cHtmlItem_00907CCA *item);
};

template <int N> struct Idx4_00907CCA {};
template <int N> struct Fill4_00907CCA : Fill4_00907CCA<N - 1> { virtual void f(Idx4_00907CCA<N>) = 0; };
template <> struct Fill4_00907CCA<0> {};
class cHtmlParserView_00907CCA : public Fill4_00907CCA<0x40 / 4>
{
public:
	virtual void M40_00907CCA(cHtmlItem_00907CCA *q, cRZString *bg);
	bool BodyTag_00907CCA();   // 0x907E42
	bool F906ACD_00907CCA();
	bool F905EA7_00907CCA(cHtmlItem_00907CCA *i);
	bool F906C26_00907CCA(cHtmlItem_00907CCA *i);
	bool F906BE1_00907CCA(cHtmlItem_00907CCA *i);
	bool F906B90_00907CCA(cHtmlItem_00907CCA *i);
	void EndTagX_00907CCA(const void *a, const void *b);   // 0x8FF7FD
	void Step_00907CCA(bool flag);
	bool Token_00907CCA(int c);
	bool TokenEx_00907CCA(cHtmlSink_00907CCA *sink, int endTok, int val);
	bool AddChild(cHtmlItem_00907CCA *item);
	bool AddChild2_00907CCA(cHtmlItem_00907CCA *item);
	bool StateB_00907CCA(cHtmlSink_00907CCA *sink);
	bool StateC_00907CCA(cHtmlSink_00907CCA *sink);
	bool Process(cHtmlSink_00907CCA *sink);
	bool FontLike_00907CCA(cHtmlItem_00907CCA *item);   // 0x90727D
	bool F906985_00907CCA(cHtmlItem_00907CCA *item);
	bool F907C3E_00907CCA(cHtmlItem_00907CCA *item);
	bool F906E59_00907CCA(cHtmlItem_00907CCA *item);
	bool F905FED_00907CCA(cHtmlItem_00907CCA *item, int n);
	bool F9063E6_00907CCA(cHtmlItem_00907CCA *item);
	unsigned F9061DC_00907CCA(cHtmlItem_00907CCA *item);
	bool F906D9B_00907CCA(cHtmlItem_00907CCA *item);
	bool F906C6B_00907CCA(cHtmlItem_00907CCA *item);
	bool F906D32_00907CCA(cHtmlItem_00907CCA *item);
	bool F9066A3_00907CCA(cHtmlItem_00907CCA *item);
	bool F906A5D_00907CCA(cHtmlItem_00907CCA *item);
	bool F90614F_00907CCA(cHtmlItem_00907CCA *item);
	bool F90097A_00907CCA(cHtmlItem_00907CCA *item);
	bool F906754_00907CCA(cHtmlItem_00907CCA *item);
	bool F906F1D_00907CCA(cHtmlItem_00907CCA *item);
	bool F906D22_00907CCA(cHtmlItem_00907CCA *item);
	bool F906F3C_00907CCA(cHtmlItem_00907CCA *item);
	bool F8FFAC2_00907CCA();   // M8FFAC2
	bool F8FFF91_00907CCA();
	cHtmlItem_00907CCA *Lookup(int key);
	void F8FEEFA_00907CCA(cHtmlItem_00907CCA *item);
	void Reset();     // 0x902D28
	void Update_00907CCA();    // 0x900E5F
	void F9056DA_00907CCA();
	bool TryAttr_00907CCA(const void *name, cRZString *out, int flag);   // 0x90072C
};
void __stdcall HtmlAssign_00907CCA(void *dst, cHtmlItem_00907CCA *item);   // 0x8FE6E2

// ---- vcall_00907CCA helpers (work/d7/prelude.txt) ----
#define VF(t, o) (*(volatile t *)((char *)this + (o)))

template <int N> struct Idx_00907CCA {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_00907CCA<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R_00907CCA> struct VT0_00907CCA : Fill<O / 4> { virtual R_00907CCA s() = 0; };
template <int O, class R_00907CCA, class A> struct VT1_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A) = 0; };
template <int O, class R_00907CCA, class A, class B> struct VT2_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B) = 0; };
template <int O, class R_00907CCA, class A, class B, class C> struct VT3_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D> struct VT4_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E> struct VT5_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA> struct VT6_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA) = 0; };
template <int O, class R_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o) { return ((VT0_00907CCA<O, R_00907CCA> *)o)->s(); }
template <int O, class R_00907CCA, class A> __forceinline R_00907CCA vcall_00907CCA(void *o, A a) { return ((VT1_00907CCA<O, R_00907CCA, A> *)o)->s(a); }
template <int O, class R_00907CCA, class A, class B> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b) { return ((VT2_00907CCA<O, R_00907CCA, A, B> *)o)->s(a, b); }
template <int O, class R_00907CCA, class A, class B, class C> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c) { return ((VT3_00907CCA<O, R_00907CCA, A, B, C> *)o)->s(a, b, c); }
template <int O, class R_00907CCA, class A, class B, class C, class D> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d) { return ((VT4_00907CCA<O, R_00907CCA, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e) { return ((VT5_00907CCA<O, R_00907CCA, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f) { return ((VT6_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA> *)o)->s(a, b, c, d, e, f); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA> struct VT7_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H> struct VT8_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I> struct VT9_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g) { return ((VT7_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h) { return ((VT8_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i) { return ((VT9_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA> struct VT10_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA, class K_00907CCA> struct VT11_00907CCA : Fill<O / 4> { virtual R_00907CCA s(A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA, K_00907CCA) = 0; };
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i, J_00907CCA j) { return ((VT10_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R_00907CCA, class A, class B, class C, class D, class E, class F_00907CCA, class G_00907CCA, class H, class I, class J_00907CCA, class K_00907CCA> __forceinline R_00907CCA vcall_00907CCA(void *o, A a, B b, C c, D d, E e, F_00907CCA f, G_00907CCA g, H h, I i, J_00907CCA j, K_00907CCA k) { return ((VT11_00907CCA<O, R_00907CCA, A, B, C, D, E, F_00907CCA, G_00907CCA, H, I, J_00907CCA, K_00907CCA> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }


#define AT(t, p, o) (*(t *)((char *)(p) + (o)))
#define HAS(i) ((unsigned)(AT(int *, i, 0x20) - AT(int *, i, 0x1c)) > 0)

#pragma code_seg(".text$00907CCA")
bool cHtmlParserView_00907CCA::AddChild(cHtmlItem_00907CCA *item)
{
    int t = FLD_00907CCA(int, 0xe8);
    bool r;
    if (t == 3)
    {
        {
            void * a_56 = (&FLD_00907CCA(int, 0x100));
            HtmlAssign_00907CCA(a_56, (*(cHtmlItem_00907CCA * volatile*)&item));
        }
        r = true;
    }
    else
    {
        if (IsInTagSet_00907CCA(t, gTS_B624B8))
        {
            r = FontLike_00907CCA(item);
        }
        else
        {
            if (IsInTagSet_00907CCA(t, gTS_B624C4))
            {
                r = F906985_00907CCA(item);
            }
            else
            {
                if (IsInTagSet_00907CCA(t, gTS_B624D0))
                {
                    r = F907C3E_00907CCA(item);
                }
                else
                {
                    if (IsInTagSet_00907CCA(t, gTS_B624DC))
                    {
                        r = F906E59_00907CCA(item);
                    }
                    else
                    {
                        r = false;
                    }
                }
            }
        }
    }
    return r;
}



#pragma code_seg()
