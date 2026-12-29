//@@block 00703420
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" int __cdecl atoi(const char*);
struct CmdLine10_00703420 { char d[0x3c]; void ctor(const char* s); int argc(); const char* argv(int i); void dtor(); };
struct Sub10_00703420 { V4 V1 V1 virtual void Set(int a, int b, int c); V4 V1 V1 virtual int Get(); };
struct IStr10_00703420 { V4 V1 virtual const char* ToChar(); };
struct Sim10_00703420 { char pad_u1[0x84]; int m84; char pad_u2[0x68]; Sub10_00703420 sub; void SimulateTimePassage_00703420(); char DoCheatCode(unsigned int id, IStr10_00703420* s); };
#pragma code_seg(".text$00703420")
char Sim10_00703420::DoCheatCode(unsigned int id, IStr10_00703420* s)
{
    unsigned int c_24 = id;
    switch (c_24)
    {
        case 0x8a78beff:
        {
            CmdLine10_00703420 c;
            c.ctor(s->ToChar());
            if (c.argc() >= 3)
            {
                int a = atoi(c.argv(1));
                int b = atoi(c.argv(2));
                int z;
                if (c.argc() > 3)
                {
                    z = atoi(c.argv(3));
                }
                else
                {
                    z = sub.Get();
                }
                sub.Set(a, b, z);
                SimulateTimePassage_00703420();
            }
            c.dtor(); // KEEP-WORSE dtor was dead after return
            break;
        }
        case 0xac07e24:
        {
            CmdLine10_00703420 c;
            c.ctor(s->ToChar());
            if (c.argc() > 1)
            {
                m84 = atoi(c.argv(1));
            }
            c.dtor();
            break;
        }
    }
    return 1;
}
#pragma code_seg()








