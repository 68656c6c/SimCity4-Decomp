//@@block 007EA5B0
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define VS1 virtual void VP(vslot,__COUNTER__)();
#define VS4 VS1 VS1 VS1 VS1
struct OS { VS4 VS4 VS1 virtual void W32(unsigned); };
struct ASS_007EA5B0 { int a, b; OS* os; int d; ASS_007EA5B0* FUN_005d9f00(void*, unsigned, unsigned, int, int); unsigned char FUN_005d9670(); long FUN_005d9d50(); };
char __cdecl FUN_005d99a0_007EA5B0(OS*, void*);
typedef std::hash_map<unsigned long, unsigned long> HM_007EA5B0;
struct Win { char pad_u1[0xf0]; void* mf0; char* mf4; char* mf8; char pad_0xfc[0x154-0xfc]; void* m154; char pad_0x158[0x428-0x158]; HM_007EA5B0 m428; void FUN_007ea5b0(void*); };
#pragma code_seg(".text$007EA5B0")
void Win::FUN_007ea5b0(void* seg)
{
    ASS_007EA5B0 s;
    s.FUN_005d9f00(seg, 0xa9c8647c, 0xe9c8647e, 1, 4);
    if (s.FUN_005d9670())
    {
        FUN_005d99a0_007EA5B0(s.os, mf0);
        FUN_005d99a0_007EA5B0(s.os, mf4 ? mf4 + 8 : 0);
        FUN_005d99a0_007EA5B0(s.os, mf8 ? mf8 + 4 : 0);
        FUN_005d99a0_007EA5B0(s.os, m154);
        s.os->W32(*(unsigned*)((char*)this + 0x438));
        for (HM_007EA5B0::iterator it = m428.begin(); it != m428.end(); ++it)
        {
            s.os->W32((*it).first);
            s.os->W32((*it).second);
        }
    }
    s.FUN_005d9d50();
}
#pragma code_seg()
