struct Holder {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void f1c(void*); };
struct Reader {
  void* m0; void* m4; Holder* m8; char mc; char unknown_0x0d[3]; int m10; char* m14; char unknown_0x18[0xc];
  void FUN_004084e0(void*, const char*, int);
  char FUN_00424a40(const char*);
  int FUN_004079a0(const char*);
};
struct Balloon {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void f14(int); virtual void f18(int); virtual void f1c(int); };
struct Trip { char unknown_0x00[0x14]; int m14; int m18; int m1c; int m20; int m24; };
extern const char* DAT_00b07d58;
extern const char* DAT_00b07d5c;
extern const char* DAT_00b07d60;
extern const char* DAT_00b07d64;
extern const char* DAT_00b07d68;
extern const char* DAT_00b07d6c;
extern const char* DAT_00b07d70;
extern const char* DAT_00b07d74;
extern const char* DAT_00b07d78;
extern const char* DAT_00b07d7c;
void RZSTLFree(void *block);
struct cSC4MySim {
  char unknown_0x00[0x1f0]; void* m1f0; char unknown_0x1f4[0x18]; Trip* m20c; char unknown_0x210[0x28]; Balloon* m238; int m23c; int m240;
  char InitFromTuning();
};
#pragma code_seg(".text$00428970")
char cSC4MySim::InitFromTuning()
{
  Reader r;
  r.FUN_004084e0(m1f0, "tuning_constants", 0);
  Balloon* b;
  Trip* t;
  if (r.FUN_00424a40(DAT_00b07d58)) { b = m238; b->f1c(r.FUN_004079a0(DAT_00b07d58)); }
  else m238->f1c(300);
  if (r.FUN_00424a40(DAT_00b07d5c)) { b = m238; b->f18(r.FUN_004079a0(DAT_00b07d5c)); }
  else m238->f18(0x5dc);
  if (r.FUN_00424a40(DAT_00b07d60)) { b = m238; b->f14(r.FUN_004079a0(DAT_00b07d60)); }
  else m238->f14(300);
  if (r.FUN_00424a40(DAT_00b07d64)) { t = m20c; t->m20 = r.FUN_004079a0(DAT_00b07d64); }
  else m20c->m20 = 1;
  if (r.FUN_00424a40(DAT_00b07d68)) { t = m20c; t->m24 = r.FUN_004079a0(DAT_00b07d68); }
  else m20c->m24 = 1;
  if (r.FUN_00424a40(DAT_00b07d6c)) { t = m20c; t->m1c = r.FUN_004079a0(DAT_00b07d6c); }
  else m20c->m1c = 1;
  if (r.FUN_00424a40(DAT_00b07d74)) { t = m20c; t->m18 = r.FUN_004079a0(DAT_00b07d74); }
  else m20c->m18 = 10;
  if (r.FUN_00424a40(DAT_00b07d70)) m240 = r.FUN_004079a0(DAT_00b07d70);
  else m240 = 10;
  if (r.FUN_00424a40(DAT_00b07d78)) { t = m20c; t->m14 = r.FUN_004079a0(DAT_00b07d78); }
  else m20c->m14 = 10;
  if (r.FUN_00424a40(DAT_00b07d7c)) m23c = r.FUN_004079a0(DAT_00b07d7c);
  else m23c = 0;
  if (r.mc) r.m8->f1c(r.m0);
  if (r.m14) RZSTLFree(r.m14);
  return 1;
}
#pragma code_seg()






