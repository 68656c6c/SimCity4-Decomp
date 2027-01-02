#include <hash_map>
struct Obj19_00809E10 { int p0, p4, p8; int f0c; int f10; int p14; int f18; int f1c; int f20; int p24; char b28, b29, b2a, b2b, b2c; };
struct Out19_00809E10 { int a, b, c, d, e; char f, g, h, i, j; };
struct Hash19_00809E10 { size_t operator()(unsigned long k) const { return k >> 2; } };
typedef std::hash_map<unsigned long, Obj19_00809E10*, Hash19_00809E10> HT19_00809E10;
struct Self19_00809E10 { char unknown_0x00[0x28]; HT19_00809E10 ht; void GetBindingInfo(unsigned long k, Out19_00809E10* o); };
#pragma code_seg(".text$00809E10")
void Self19_00809E10::GetBindingInfo(unsigned long k, Out19_00809E10* o)
{
    HT19_00809E10::const_iterator it = ht.find(k);
    HT19_00809E10::const_iterator e = ht.end();
    if (it != e) {
        Obj19_00809E10* v = (*it).second;
        o->a = v->f10;
        o->b = v->f0c;
        o->c = v->f18;
        o->d = v->f1c;
        o->e = v->f20;
        o->f = v->b28;
        o->g = v->b29;
        o->h = v->b2a;
        o->i = v->b2b;
        o->j = v->b2c;
    }
}
#pragma code_seg()








