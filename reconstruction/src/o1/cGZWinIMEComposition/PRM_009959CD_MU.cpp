// flags: o1
// Text and attribute loader of a text host window (names inferred).
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
template <class T> struct W_prmw_009959CD { T v; W_prmw_009959CD() {} W_prmw_009959CD(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_009959CD &operator=(T x) { v = x; return *this; } };

struct cBrowserString_009959CD
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	std::string &Str_009959CD() { return *reinterpret_cast<std::string *>(data + 4); }
};
#include <string>
typedef unsigned short u16_009959CD;
typedef std::basic_string<u16_009959CD, std::char_traits<u16_009959CD>, std::allocator<u16_009959CD> > tWString_009959CD;

template <int N> struct Idx_009959CD {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009959CD<N>) = 0; };
template <> struct Fill<0> {};

void RZWideToRZString_009959CD(const u16_009959CD *s, unsigned len, unsigned flags, cRZString *out);   // 0x00911358

struct SrcPair_009959CD { const u16_009959CD *text; const uint8_t *attr; W_prmw_009959CD<unsigned> n; };
struct FileBuf_009959CD { uint8_t *data; bool ResizeNotInline478AA0(unsigned n); };
struct ObjCC_009959CD : Fill<0xcc / 4> { virtual void mcc(char v); };
struct ObjC0_009959CD : Fill<0xc0 / 4> { virtual int mc0(const char *p, unsigned n); };
struct ObjC0b_009959CD : Fill<0xc0 / 4> { virtual void mc0(cRZString *s, unsigned a); };
struct Host84_009959CD : Fill<0x84 / 4> { virtual void m84_009959CD(SrcPair_009959CD *p); };

struct TextHost_009959CD : Host84_009959CD
{
	char pad_0x4[0x160 - 4];
	W_prmw_009959CD<int> f160;
	char pad_0x164[0x1a8 - 0x164];
	ObjC0_009959CD *p1a8;
	char pad_0x1ac[0x2c8 - 0x1ac];
	FileBuf_009959CD buf;
	void SetCompositionString(SrcPair_009959CD *t);
};

template <class T> inline T *W_addr_009959CD(T &r) { return &r; }
#pragma code_seg(".text$009959CD")
void TextHost_009959CD::SetCompositionString(SrcPair_009959CD *t)
{
    FileBuf_009959CD c_56;
    {
        SrcPair_009959CD *c_75;
        {
            FileBuf_009959CD c_5;
            {
                cBrowserString_009959CD s;
                c_75 = t;
                if (c_75 != 0)
                {
                    if (t->text)
                    {
                        tWString_009959CD v(t->text, t->n);
                        s.Construct();
                        {
                            const u16_009959CD * c_17 = v.data();
                            unsigned a_356 = (v.end() - c_17);
                            RZWideToRZString_009959CD(c_17, a_356, 0x10, (cRZString *)&s);
                        }
                        {
                            ObjC0_009959CD * c_232;
                            c_232 = p1a8;
                            unsigned a_287 = (c_232->mc0(((cRZString *)&s)->c_str(), ((cRZString *)&s)->size())) + f160 * 2 + 4;
                            ((ObjCC_009959CD *)((char *)this + 8))->mcc(a_287);
                        }
                        ((ObjC0b_009959CD *)((char *)this + 0xe0))->mc0((cRZString *)&s, 0);
                        s.Destroy();
                    }
                    if (t->attr != 0)
                    {
                        c_5 = buf;
                        c_56 = buf;
                        {
                            FileBuf_009959CD c_193;
                            c_193 = buf;
                            FileBuf_009959CD c_109 = c_193;
                        }
                        buf.ResizeNotInline478AA0(t->n);
                        for (unsigned i = 0; i < t->n; i++)
                        {
                            {
                                *W_addr_009959CD(buf.data[i]) = (t->attr)[i];
                            }
                            if (4 <= buf.data[i])
                            {
                                *W_addr_009959CD(buf.data[i]) = 0;
                            }
                        }
                    }
                    SrcPair_009959CD * c_305 = t;
                    m84_009959CD(c_305);
                }
            }
        }
    }
}
#pragma code_seg()
