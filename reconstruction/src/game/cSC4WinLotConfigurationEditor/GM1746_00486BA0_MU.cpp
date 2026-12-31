#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Ctl_00486BA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Rel();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c();
    virtual void SetV(int, int); virtual void vfn_0x74(); virtual int GetV(); };
struct Wd_00486BA0 { V1 V1 virtual void Rel(); V1 V1 virtual void v14(); V16 V4 V4 V4 V1 V1 virtual char Get(unsigned, unsigned, Ctl_00486BA0**); };
struct Mgr_00486BA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void v18(Wd_00486BA0*); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void v28(Wd_00486BA0*, int); };
struct LotCfg_00486BA0;
struct Host { V16 V16 V4 V1 virtual void v94(LotCfg_00486BA0*); V1 V1 V1 virtual int va4(Wd_00486BA0*); };
struct LotInfo_00486BA0 { char pad_u1[0x20]; unsigned char b20; unsigned char b21; };
extern Mgr_00486BA0* DAT_00b43ce0_00486BA0;
extern unsigned DAT_00b43dc8_00486BA0;
Wd_00486BA0* FUN_005f9390_00486BA0(unsigned*, unsigned, unsigned);
struct LotCfg_00486BA0 {
  void* vt; Host* m_4; char pad_u2[0x188]; LotInfo_00486BA0* m_190;
  void FUN_00486080_00486BA0(int, int, int);
  char DoSetLotSizeUI();
};
#pragma code_seg(".text$00486BA0")
char LotCfg_00486BA0::DoSetLotSizeUI()
{
  unsigned key[3];
  Ctl_00486BA0* ctl;
  key[0] = 0;
  key[1] = 0x96a006b0;
  key[2] = 0xe9263de5;
  char res = 0;
  unsigned g = DAT_00b43dc8_00486BA0;
  Wd_00486BA0* w = FUN_005f9390_00486BA0(key, g, 0x8926eebe);
  if (w) {
    if (w->Get(0x926ecd9, 0x412ce496, &ctl)) {
      ctl->SetV(m_190->b20 - 1, 1);
      ctl->Rel();
    }
    if (w->Get(0xe926ed2e, 0x412ce496, &ctl)) {
      ctl->SetV(m_190->b21 - 1, 1);
      ctl->Rel();
    }
    DAT_00b43ce0_00486BA0->v28(w, 1);
    int r = m_4->va4(w);
    DAT_00b43ce0_00486BA0->v18(w);
    m_4->v94(this);
    if (r == 0x42b7c356) {
      res = 1;
      int x = 1;
      int y = x;
      if (w->Get(0x926ecd9, 0x412ce496, &ctl)) {
        x = ctl->GetV() + 1;
        ctl->Rel();
      }
      if (w->Get(0xe926ed2e, 0x412ce496, &ctl)) {
        y = ctl->GetV() + 1;
        ctl->Rel();
      }
      FUN_00486080_00486BA0(x, y, 1);
    }
    w->v14();
    w->Rel();
  }
  return res;
}
#pragma code_seg()






