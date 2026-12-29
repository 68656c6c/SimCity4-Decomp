//@@block 00527040
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct Strm_527_00527040 { V4 V1 V1 V1 virtual void s7(unsigned short); V1 virtual void s9(unsigned); V4 V4 virtual bool s18(); };
typedef std::hash_map<unsigned long, unsigned short> HSet_527_00527040;
int __cdecl Out_005d9fd0_00527040(Strm_527_00527040 *s, unsigned char b);
struct Mgr_527_00527040 {
    char pad_u1[0x9e4]; unsigned char b9e4; char q[0xa28 - 0x9e5]; HSet_527_00527040 set;
    bool Write(Strm_527_00527040 *s);
};
#pragma code_seg(".text$00527040")
bool Mgr_527_00527040::Write(Strm_527_00527040 *s)
{
    s->s7(2);
    s->s9(*(unsigned *)((char *)this + 0xa38));
    HSet_527_00527040::iterator it;
    for (it = set.begin(); it != set.end(); ++it)
    {
        unsigned short c = (*it).second;
        s->s9((*it).first);
        s->s7(c);
    }
    Out_005d9fd0_00527040(s, b9e4);
    return !s->s18();
}
#pragma code_seg()

