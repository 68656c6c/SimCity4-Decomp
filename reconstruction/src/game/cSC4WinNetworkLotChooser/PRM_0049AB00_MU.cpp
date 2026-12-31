#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct IQ_0049AB00 { virtual bool QI(unsigned, void **); virtual void AddRef(); virtual void Release(); };
struct IW_0049AB00 : IQ_0049AB00 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void S30(int, int, int); };
struct IE_0049AB00 { V16 V16 V4 V4 V1 V1 virtual IQ_0049AB00 *S42(); };
struct IG_0049AB00 { V16 V16 V4 virtual unsigned S36(IQ_0049AB00 **, unsigned *); };
struct LSet_0049AB00 { void *hdr; unsigned count; void insert(void *, void *); };
extern IE_0049AB00 *DAT_00b43cec_0049AB00;
extern IG_0049AB00 *DAT_00b43ca8_0049AB00;
struct Chooser_0049AB00 {
    V16 V16 V4 virtual void S36(unsigned, unsigned, IW_0049AB00 **);
    char pad_0x4[0x128 - 4];
    IQ_0049AB00 *p128; IW_0049AB00 *p12c; char pad_0x130[4]; LSet_0049AB00 s134;
    short SetupLotConfigurationList_0049AB00();
    void PostInit();
};
template <class R_0049AB00, class T> inline void RelC_prm_0049AB00(T *&p) { if (p) { T *t = p; p = 0; ((R_0049AB00 *)t)->Release(); } }
#pragma code_seg(".text$0049AB00")
void Chooser_0049AB00::PostInit()
{
    if (!p12c)
    {
        RelC_prm_0049AB00<IW_0049AB00>(p12c);
        S36(0x91c91ba, 0xdaa6b9be, &p12c);
        p12c->S30(2, 1, 0);
    }
    if (!(p128))
    {
        IQ_0049AB00 *n = DAT_00b43cec_0049AB00->S42();
        IQ_0049AB00 *old = p128;
        if (n != old)
        {
            if (n != 0)
            {
                n->AddRef();
            }
            p128 = n;
            if (old)
            {
                old->Release();
            }
        }
    }
    if (!s134.count)
    {
        IG_0049AB00 *g = DAT_00b43ca8_0049AB00;
        if (g)
        {
            unsigned count = 0;
            count = g->S36(0, &count);
            IQ_0049AB00 **buf = (IQ_0049AB00 **)operator new((count * 4));
            g->S36(buf, &count);
            unsigned i = 0;
            if (i < count)
            {
                do
                {
                    IQ_0049AB00 *o = buf[i];
                    void *tmp;
                    if (o->QI(0x856c8cf7, &tmp))
                    {
                        char res[8];
                        s134.insert(res, &tmp);
                    }
                    o->Release();
                    i++;
                }
                while (i < count);
            }
        }
    }
    SetupLotConfigurationList_0049AB00();
}
#pragma code_seg()
