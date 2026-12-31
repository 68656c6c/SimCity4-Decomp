#include <hash_map>
#include <hash_set>
#include <hash_map>
#define F(t,o) (*(t*)((char*)this + (o)))
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void w8(unsigned char); virtual void vfn_0x18(); virtual void w16(unsigned short); virtual void vfn_0x20(); virtual void w32(unsigned);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual void wp(void*);
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual char fail(); };
typedef std::hash_set<unsigned long> S69_0069D920;
struct V69_0069D920 { unsigned char b8; unsigned short wa; char data[4]; };
typedef std::hash_map<unsigned long, V69_0069D920> M69_0069D920;
char FUN_005d99a0_0069D920(S*, unsigned);
void FUN_005daff0_0069D920(S*, void*);
struct C69_0069D920 {
    int f0[3];
    unsigned fc;
    S69_0069D920 h1;
    M69_0069D920 h2;
    int f38;
    int f3c;
    bool Write(S* s);
};
#pragma code_seg(".text$0069D920")
bool C69_0069D920::Write(S* s)
{
    s->w16(6);
    s->w32(h1.size());
    for (S69_0069D920::iterator it = h1.begin(); it != h1.end(); ++it)
        s->w32(*it);
    s->w32(h2.size());
    for (M69_0069D920::iterator i = h2.begin(); i != h2.end(); ++i)
    {
        s->w32((*i).first);
        s->w8((*i).second.b8);
        s->w16((*i).second.wa);
        s->wp((*i).second.data);
    }
    FUN_005d99a0_0069D920(s, fc);
    FUN_005daff0_0069D920(s, &f38);
    FUN_005daff0_0069D920(s, &f3c);
    return s->fail() == 0;
}
#pragma code_seg()



