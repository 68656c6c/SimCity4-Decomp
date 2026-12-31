typedef unsigned int uint;
typedef unsigned char uchar;
typedef unsigned short ushort;
#define M(T,o) ((T *)((char *)this + (o)))
struct Rel { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct St {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void U8(void *p);
    virtual void vfn_0x18();
    virtual void U16(void *p);
    virtual void U32(void *p);
    virtual void F32(void *p);
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void S12(void *p);
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void S15(void *p);
};
struct Sec { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Read(St *s); };
struct Disp { char unknown_0x00[0xc]; Sec sec; void Shutdown_00434670(); };
char ReadGZ_005d9730(St *s, uint id, void *slot, int x);
void Rd_005da070(St *s, void *p);
void Rd_005d9fa0(St *s, void *p);
void Rd_005da1c0(St *s, void *p);
__forceinline void Reset(Rel **slot)
{
    Rel *c = *slot;
    if (c)
    {
        *slot = 0;
        c->Release();
    }
}
struct MySim {
    char AdvRead_00410af0(St *s);
    char Read(St *s);
};
#pragma code_seg(".text$00425490")
char MySim::Read(St *s)
{
    ushort ver;
    s->U16(&ver);
    uchar b;
    s->U8(&b);
    if ((*M(int, 0xb4) = b) != 0)
    {
        s->U8(M(int, 0xb0));
        Rel **slot = M(Rel *, 0xb8);
        Reset(slot);
        ReadGZ_005d9730(s, 0x87dda3a9, slot, 0);
        s->F32(M(int, 0xbc));
        s->F32(M(int, 0xc0));
        slot = M(Rel *, 0xd4);
        Reset(slot);
        ReadGZ_005d9730(s, 0x87dda3a9, slot, 0);
        s->U32(M(int, 0xdc));
        s->U32(M(int, 0xe0));
        s->U32(M(int, 0xe4));
        s->U32(M(int, 0xe8));
        s->F32(M(int, 0xf0));
        Rd_005da070(s, M(int, 0xf4));
        s->U8(&b);
        *M(int, 0x100) = b;
        s->U16(M(int, 0x104));
        s->U8(M(int, 0x106));
        Rd_005d9fa0(s, M(int, 0x107));
        s->S15(M(int, 0x108));
        s->U8(M(int, 0x11c));
        s->U8(M(int, 0x11d));
        s->F32(M(int, 0x120));
        s->S15(M(int, 0x124));
        s->F32(M(int, 0x148));
        Rd_005d9fa0(s, M(int, 0x14c));
        s->F32(M(int, 0x150));
        int *p = M(int, 0xc4);
        int n = 3;
        do
        {
            s->S12(p);
            p++;
        } while (--n);
        s->U8(M(int, 0x1cc));
        s->S12(M(int, 0x1d0));
        p = M(int, 0x19c);
        n = 6;
        do
        {
            s->S12(p);
            p++;
        } while (--n);
        s->U8(M(int, 0x1cd));
        s->S12(M(int, 0x1d4));
        p = M(int, 0x1b4);
        n = 6;
        do
        {
            s->S12(p);
            p++;
        } while (--n);
        if (ver >= 0xb)
        {
            if (ver < 0xf)
            {
                int dummy;
                s->U32(&dummy);
                s->U32(&dummy);
                s->U32(&dummy);
                s->U32(&dummy);
                s->U32(&dummy);
            }
            else
            {
                Rd_005da070(s, M(int, 0x240));
                Rd_005da070(s, M(int, 0x24c));
            }
        }
        if (ver >= 0x11)
        {
            s->U32(M(int, 0x1f8));
            s->U32(M(int, 0x1fc));
        }
        if (ver >= 0xc)
        {
            if (ver >= 0xd)
            {
                Rel **sl = M(Rel *, 0x200);
                if (*sl)
                {
                    ((Disp *)*sl)->Shutdown_00434670();
                    Reset(sl);
                }
                Reset(sl);
                ReadGZ_005d9730(s, 0xeb8b6f9a, sl, 0);
            }
            else
            {
                (*M(Disp *, 0x200))->sec.Read(s);
            }
            Rd_005da1c0(s, M(int, 0x25c));
            uchar has;
            Rd_005d9fa0(s, &has);
            if (has)
            {
                Rel **sl = M(Rel *, 0x23c);
                Reset(sl);
                ReadGZ_005d9730(s, 0xc9b6d7d6, sl, 0);
            }
        }
        else
        {
            Reset(M(Rel *, 0x200));
        }
        if (ver >= 0xe)
            Rd_005d9fa0(s, M(int, 0x239));
        if (ver >= 0x10)
            s->U32(M(int, 0x28c));
    }
    return AdvRead_00410af0(s);
}
#pragma code_seg()







