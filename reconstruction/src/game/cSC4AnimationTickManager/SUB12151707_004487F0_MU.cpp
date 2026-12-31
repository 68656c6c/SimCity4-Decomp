#include <hash_set>
#include "cRZTimer.h"
typedef unsigned int uint;
struct Unit_004487F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void s3(void*); };
struct PtrHash_004487F0 { uint operator()(Unit_004487F0* p) const { return (uint)p; } };
typedef std::hash_set<Unit_004487F0*, PtrHash_004487F0> Set;
struct Aud_004487F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void s16(uint);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void s21(float); };
struct LNode_004487F0 { LNode_004487F0* next; };
template<class T> __forceinline const T& minr_004487F0(const T& a, const T& b) { return b < a ? b : a; }
template<class T> __forceinline const T& maxr_004487F0(const T& a, const T& b) { return a < b ? b : a; }
struct Am_004487F0 {
  char _0[0x2d]; char busy; char _2e[2]; Aud_004487F0* aud; int _34; cRZTimer t38;
  uint x50, x54, x58, x5c; float x60; uint x64[8]; uint x84, x88; char x8c, x8d; char _8e[2];
  uint x90; int _94; cRZTimer t98; LNode_004487F0* xb0; Set sb4; Set sets[4]; uint x118[4];
  void FUN_00448730_004487F0();
  uint DoAnimationTick();
};
#pragma code_seg(".text$004487F0")
uint Am_004487F0::DoAnimationTick()
{
    uint t;
    uint result = 0;
    bool failed = false;
    uint idx;
    if (busy)
    {
        goto fin;
    }
    {
        uint prev = x58;
        {
            t = x50;
            idx = (x5c = x5c + 1) & 7;
            busy = 1;
            try {
    x58 = t38.GetElapsedTime();
    if (idx == 0) {
      float r = 1000000.0f / (float)(x58 - prev + 3);
      x60 = (r - x60) * 0.125f + x60;
    }
    if (x8d) {
      if (x84 == 0)
        goto all;
      if (t98.GetElapsedTime() >= x90) {
        x8c = 1;
        t98.Reset();
      }
    }
    if (x84 != 0 && !x8c)
      goto out;
all:
    result = x50;
    for (uint i = 0; i < 4; i++) {
      uint mask = 1u << i;
      if (x64[idx] & mask) {
        if (sets[i].size() != 0) {
          uint last = x118[i];
          if (x8c)
            x58 = x88 + last;
          uint d = x58 - last;
          t = minr_004487F0(x54, d);
          t = maxr_004487F0(x50, t);
          float dt = (float)t * 0.001f;
          aud->s16(t);
          aud->s21(dt);
          Set& set = sets[i];
          for (Set::iterator it = set.begin(); it != set.end(); ) {
            Unit_004487F0* u = *it;
            ++it;
            if (sb4.size() != 0 && sb4.find(u) != sb4.end())
              continue;
            u->s3(aud);
          }
          if (result <= x50)
            result = t;
        }
        x118[i] = x58;
      }
    }
    if (x8c)
      x8c = 0;
out:
    ;
  } catch (...) {
    if (!failed) {
      busy = 0;
      LNode_004487F0* l = xb0;
      if (l->next != l)
        FUN_00448730_004487F0();
    }
    throw;
  }
  if (!failed) {
    busy = 0;
    LNode_004487F0* l = xb0;
    if (l->next != l)
      FUN_00448730_004487F0();
  }
fin:
  return result;
        }
    }
}
#pragma code_seg()
