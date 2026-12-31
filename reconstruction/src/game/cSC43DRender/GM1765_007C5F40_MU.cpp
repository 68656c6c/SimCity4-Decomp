typedef unsigned int uint;
struct Col4_007C5F40 { int a, b, c, d; };
struct Col4f_007C5F40 { float a, b, c, d; Col4f_007C5F40(float x, float y, float z, float w) : a(x), b(y), c(z), d(w) {} };
struct S3DRes_007C5F40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void* Model(); };
struct ResMgr_007C5F40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Find(int* key, uint type, S3DRes_007C5F40** res, int a, int b); };
extern ResMgr_007C5F40* DAT_00b43ca8_007C5F40;
extern float DAT_00b4e1f8_007C5F40;
char FUN_007c5e20_007C5F40(void* m, uint id, int n, void* v);
struct DrawCtx_007C5F40 { void FUN_007d4f80(int i, Col4_007C5F40* c); };
struct Render3D_007C5F40 { char unknown_0x00[0x11c]; DrawCtx_007C5F40* m11c; void ReadProperties(); };
#pragma code_seg(".text$007C5F40")
void Render3D_007C5F40::ReadProperties()
{
    S3DRes_007C5F40* res;
    int key[3];
    res = 0;
    key[0] = 0x6534284a;
    key[1] = 0x690f693f;
    key[2] = 0x4a639ef2;
    if (DAT_00b43ca8_007C5F40->Find(key, 0xa52160f5, &res, 0, 0))
    {
        void* m = res->Model();
        Col4f_007C5F40 cf_007C5F40(DAT_00b4e1f8_007C5F40, DAT_00b4e1f8_007C5F40, DAT_00b4e1f8_007C5F40, DAT_00b4e1f8_007C5F40);
        Col4_007C5F40 &c = *(Col4_007C5F40 *)&cf_007C5F40;
        if (FUN_007c5e20_007C5F40(m, 0xea639fb1, 4, &c))
        {
            m11c->FUN_007d4f80(0, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb2, 4, &c))
        {
            m11c->FUN_007d4f80(1, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb3, 4, &c))
        {
            m11c->FUN_007d4f80(2, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb4, 4, &c))
        {
            m11c->FUN_007d4f80(3, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb5, 4, &c))
        {
            m11c->FUN_007d4f80(4, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb6, 4, &c))
        {
            m11c->FUN_007d4f80(5, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb7, 4, &c))
        {
            m11c->FUN_007d4f80(6, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb8, 4, &c))
        {
            m11c->FUN_007d4f80(7, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fb9, 4, &c))
        {
            m11c->FUN_007d4f80(8, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fba, 4, &c))
        {
            m11c->FUN_007d4f80(9, &c);
        }
        if (FUN_007c5e20_007C5F40(m, 0xea639fbb, 4, &c))
        {
            m11c->FUN_007d4f80(10, &c);
        }
    }
    if (res)
    {
        res->Release();
    }
}
#pragma code_seg()


