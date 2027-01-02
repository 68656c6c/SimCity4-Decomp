#include "SC4MessageIDs.h"
struct L12Unk { virtual bool QI(unsigned long, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
struct L12B0 { virtual void a0(); int m4; };
struct L12B8 { virtual bool Shutdown(); };
struct L12BC { virtual void c0(); };
struct L12R {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Unreg(L12B8*); };
struct L12M24 : L12Unk { int p; L12R sub; };
struct L12M20 : L12Unk {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void Stop();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Detach(L12B8*); };
struct L12M28 : L12Unk { virtual void vfn_0x0c(); virtual void Set(int); virtual bool Active(); };
struct L12Msg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void RemoveNotification(L12BC*, unsigned long); };
extern L12Msg* DAT_00b43ccc;
struct L12Full : L12B0, L12B8, L12BC { int m10; int m14; bool m18; int m1c; L12M20* m20; L12M24* m24; L12M28* m28; bool Shutdown(); };
#pragma code_seg(".text$005770E0")
bool L12Full::Shutdown()
{
  if (m18) {
    m18 = false;
    if (m28 && m28->Active()) m28->Set(1);
    L12Msg* ms = DAT_00b43ccc;
    if (ms) {
      ms->RemoveNotification(this, kSC4MessageEffectDone);
      ms->RemoveNotification(this, kSC4MessageEffectLocation);
    }
    if (m20) {
      m20->Stop();
      m20->Detach(this);
      m20->Release();
      m20 = 0;
    }
    m24->sub.Unreg(this);
    if (m24) {
      m24->Release();
      m24 = 0;
    }
  }
  return true;
}
#pragma code_seg()




