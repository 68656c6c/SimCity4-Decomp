#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G16_006BA6B0 { V64 V16 V4 V4 V4 V1 virtual int W(); virtual int H(); };
struct O16_006BA6B0 { V16 V16 V16 V1 virtual void F(int* r, float p, int a, int b); };
struct T16_006BA6B0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void Level(int* r, int a, int b, int c, float m, int d); };
struct GG16_006BA6B0 { V1 virtual void AddRef(); virtual void Release(); V16 V16 V1 virtual T16_006BA6B0* Get(); };
extern GG16_006BA6B0* DAT_00b43d68_006BA6B0;
struct Z16_006BA6B0 { char p[0x38]; float f38; char pad_0x3c[0x20]; G16_006BA6B0* g; O16_006BA6B0* o; void LevelRect(int* r, float p, bool f); };
#pragma code_seg(".text$006BA6B0")
void Z16_006BA6B0::LevelRect(int* r, float p, bool f)
{
    G16_006BA6B0 *c_208;
    f38 = p;
    int L[4];
    {
        L[0] = r[0] < 0 ? 0 : r[0];
        if (r[1] < 0)
        {
            L[1] = 0;
        }
        else
        {
            L[1] = r[1];
        }
        L[2] = r[2] >= g->W() ? g->W() : r[2];
        {
            if (r[3] >= (*(G16_006BA6B0* *)&g)->H())
            {
                c_208 = g;
                L[3] = c_208->H();
            }
            else
            {
                L[3] = r[3];
            }
        }
        if (f)
        {
            o->F(L, p, 1, 5);
            return;
        }
        {
            GG16_006BA6B0* c_91 = DAT_00b43d68_006BA6B0;
            c_91->AddRef();
            {
                T16_006BA6B0* t = c_91->Get();
                t->AddRef();
                t->Level(r, 0, 1, 1, 3.4028235e38f, 0);
                t->Release();
            }
            c_91->Release();
        }
    }
}
#pragma code_seg()
