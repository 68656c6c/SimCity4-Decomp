//@@block 0079D8D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern void* g_a80810_0079D8D0;
extern void FUN_0090cf63_0079D8D0(void*);
struct HfStr_0079D8D0 {
  void* vt; char* d; char pad_u1[0xc];
  HfStr_0079D8D0(const char*);
  __forceinline ~HfStr_0079D8D0() { vt = &g_a80810_0079D8D0; if (d) FUN_0090cf63_0079D8D0(d); }
};
struct HfSl_0079D8D0 {
  void* vt; char* d; char pad_u2[0x18];
  HfSl_0079D8D0(unsigned, unsigned, int);
  __forceinline ~HfSl_0079D8D0() { vt = &g_a80810_0079D8D0; if (d) FUN_0090cf63_0079D8D0(d); } };
struct HfChild_0079D8D0 {
  virtual int q(); virtual void AddRef(); virtual void Release();
  V16 V16 V16 V1  V1 V1 V1 virtual void f55(int, int, int, int);
  V4 V4 virtual void f64(unsigned);
};
struct HfList_0079D8D0 {
  V1 V1 V1 virtual HfChild_0079D8D0* f3();
  V4 V4 V1 V1 V1 virtual void f15(void*);
  V4 V1 virtual void f21(const HfStr_0079D8D0&, int, int, int);
  virtual void f22(const HfSl_0079D8D0&, int);
  V1 V1 V1 virtual void f26(int);
  V16 V16 V4 V4 V4 V1 V1 virtual void f73(int, int, int);
};
struct HfGz_0079D8D0 { V1 V1 V1 virtual char f3(unsigned, unsigned, void*); };
extern HfGz_0079D8D0* FUN_0090ddf1_0079D8D0();
struct HfWin_0079D8D0 {
  V4 V4 V4 V1 V1 virtual void f14(void*);
  V16 V4 V4 V1 V1 virtual int f41_0079D8D0(); virtual int f42_0079D8D0();
  V4 V4 V4 virtual void f55(int, int, int, int);
  V16 V16 V4 V4 V4 virtual void f100_0079D8D0(int);
  V4 V1 V1 virtual void f107_0079D8D0(int, int, int);
  char pad_0xd8[0xd4]; HfList_0079D8D0* m_d8; char m_dc[4];
  char get_init_flag_0079D8D0(); void BaseInit_0079D8D0();
  char Init();
};
#pragma code_seg(".text$0079D8D0")
char HfWin_0079D8D0::Init()
{
    if (!get_init_flag_0079D8D0())
    {
        BaseInit_0079D8D0();
        f55(0x14, 0x14, 0x1a8, 0x120);
        f100_0079D8D0(1);
        f107_0079D8D0(0x19, 3, 0xdc);
        if (FUN_0090ddf1_0079D8D0()->f3(0x1aa52ea4, 0x3aa52e64, &m_d8))
        {
            HfChild_0079D8D0* c = m_d8->f3();
            c->AddRef();
            c->f64(0x9aedef7c);
            c->f55(8, 8, f41_0079D8D0() - 8, f42_0079D8D0() - 8);
            m_d8->f73(4, 4, 4);
            m_d8->f21(HfStr_0079D8D0("*.bmp"), 0, 0, 0);
            m_d8->f21(HfStr_0079D8D0("*.png"), 0, 0, 0);
            m_d8->f21(HfStr_0079D8D0("*.gif"), 0, 0, 0);
            m_d8->f21(HfStr_0079D8D0("*.jpg"), 0, 0, 0);
            m_d8->f21(HfStr_0079D8D0("*.jpeg"), 0, 0, 0);
            m_d8->f21(HfStr_0079D8D0("*.tga"), 0, 0, 0);
            
                HfSl_0079D8D0 s(0x6a231eaa, 0x4a9f1428, 1);
                m_d8->f22(s, 0);
                m_d8->f26(0);
                m_d8->f15(m_dc);
                f14(c);
                c->Release();
            
        }
        else
        {
            goto fail;
        }
    }
    return 1;
    fail:
    return 0;
}
#pragma code_seg()


