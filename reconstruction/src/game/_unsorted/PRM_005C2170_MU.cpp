extern "C" __declspec(dllimport) int __stdcall InternetConnectA_005C2170(int, int, int, const char *, const char *, int, int, int);
struct Srv5C_005C2170 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Name(); };
struct Res5C_005C2170 { virtual void vfn_0x00(); virtual void s1(); Res5C_005C2170 *FUN_005c1f20(int, int); };
struct Cli5C_005C2170 { int pad; int hInet; Res5C_005C2170 *FUN_005c2170_005C2170(Srv5C_005C2170 *s, int port, int fl); };
#pragma code_seg(".text$005C2170")
Res5C_005C2170 *Cli5C_005C2170::FUN_005c2170_005C2170(Srv5C_005C2170 *s, int port, int fl)
{
    if (hInet != 0)
    {
        if ((char)fl)
        {
            int a_2 = 0x1bb;
            port = (int)(InternetConnectA_005C2170(hInet, s->Name(), a_2, "", "", 3, 0, 0));
        }
        else
        {
            int a_2 = port;
            port = (int)(InternetConnectA_005C2170(hInet, s->Name(), a_2, "", "", 3, 0, 0));
        }
        if (port != 0)
        {
            void *m = operator new(0x10);
            if (m != 0)
            {
                Res5C_005C2170 *r = ((Res5C_005C2170 *)m)->FUN_005c1f20(port, fl);
                if (r != 0)
                {
                    r->s1();
                    return r;
                }
            }
        }
    }
    return 0;
}
#pragma code_seg()
