#include <hash_map>
//@@block 0069D920
#include <hash_set>
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define F(t,o) (*(t*)((char*)this + (o)))
struct S { V4 V1 virtual void w8(unsigned char); V1 virtual void w16(unsigned short); V1 virtual void w32(unsigned); V1 V1 V1 V1 V1 virtual void wp(void*);  V1 V1 virtual char fail(); };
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



