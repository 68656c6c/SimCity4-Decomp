#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int u32;
struct Tex_7A9 { void Release(); };
struct IFac_7A9 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(u32, Tex_7A9**); };
struct IFw_7A9 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSvc(u32, u32, void*); };
IFw_7A9* GetFw_7A9();
struct SSP_7A9 { IFac_7A9* p; __forceinline SSP_7A9() { p = 0; IFw_7A9* f = GetFw_7A9(); if (f) f->GetSvc(0x1ac0e11a, 0xfac0e219, &p); } ~SSP_7A9(); };
struct IWin_7A9 { V16 V16 V4 V4 V1 virtual int W(); virtual int H(); };
struct Clouds_7A9 {
  V4 V4 V1 V1 virtual IWin_7A9* Parent();
  V16 V4 V4 V4 V1 V1 virtual int W(); virtual int H();
  V4 V4 V4 virtual void SetArea(int, int, int, int);
  V4 V4 virtual void Set64(u32);
  char pad_0x4[0xf8 - 4]; long mf8; unsigned mfc; float m100; float m104; char pad_0x108[0x118 - 0x108]; Tex_7A9* tex[4];
  bool initFlag(); void BaseInit(); bool Init(); };
#pragma code_seg(".text$007A99C0")
bool Clouds_7A9::Init()
{
    if (!initFlag())
    {
        BaseInit();
        Set64(0x6a0af41d);
        SSP_7A9 f;
        if (f.p)
        {
            Tex_7A9** slot = tex;
            for (int i = 0; i < 4; i++, slot++)
            {
                IFac_7A9* c_266 = f.p;
                Tex_7A9* c_259 = *slot;
                if (c_259)
                {
                    *slot = 0;
                    c_259->Release();
                }
                c_266->Get(0x4a624656 + i, slot);
            }
        }
        IWin_7A9* p = Parent();
        IWin_7A9* q = Parent();
        SetArea(0, 0, q->W(), p->H());
        mf8 = 0;
        m100 = (float)W();
        mfc = 0;
        m104 = (float)H();
    }
    return true;
}
#pragma code_seg()




