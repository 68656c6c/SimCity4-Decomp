#pragma intrinsic(strlen)
extern "C" unsigned strlen(const char *);
extern "C" char PTR_FUN_00a80810_004584A0;
void RZSTLFree(void *block);
void *RZSTLAlloc(unsigned size);
struct Str_004584A0 {
  char *b, *e, *c;
  void FUN_00407fa0(const char *a, const char *z, char *al);
  void FUN_00408420(const char *a, const char *z, char *al);
  __forceinline Str_004584A0() {}
  __forceinline Str_004584A0(const Str_004584A0 &o) { b = o.b; e = o.e; c = o.c; }
  __forceinline ~Str_004584A0() { if (b) RZSTLFree(b); }
};
extern "C" Str_004584A0 __cdecl FUN_0041e270_004584A0(const Str_004584A0 &a, const char *s);
extern "C" Str_004584A0 __cdecl FUN_0044d440_004584A0(const Str_004584A0 &a, char c);
extern "C" char __cdecl FUN_00418a40_004584A0(const Str_004584A0 &a, const char *s);
struct RStrNV_004584A0 {
  void *vp; Str_004584A0 s; int x;
  __forceinline RStrNV_004584A0(const char *p) {
    s.b = 0; s.e = 0; s.c = 0;
    char al;
    s.FUN_00407fa0(p, p + strlen(p), &al);
    vp = &PTR_FUN_00a80810_004584A0; x = 0;
  }
};
struct RStr_004584A0 {
  void *vp; Str_004584A0 s; int x;
  RStr_004584A0 *FUN_00408480(const char *p);
  void FUN_0090eac5();
  __forceinline RStr_004584A0(const char *p) { FUN_00408480(p); }
  __forceinline RStr_004584A0(const Str_004584A0 &o) {
    s.b = 0; s.e = 0; s.c = 0;
    char al;
    s.FUN_00408420(o.b, o.e, &al);
    vp = &PTR_FUN_00a80810_004584A0; x = 0;
  }
  __forceinline RStr_004584A0() {
    s.b = 0; s.e = 0; s.c = 0;
    char *m = (char *)RZSTLAlloc(8);
    s.b = m; s.e = m; s.c = m + 8;
    *m = 0;
    vp = &PTR_FUN_00a80810_004584A0; x = 0;
  }
  __forceinline ~RStr_004584A0() { vp = &PTR_FUN_00a80810_004584A0; }
};
extern "C" char __cdecl FUN_00919e96_004584A0(RStr_004584A0 *p);
struct Ini_004584A0 {
  char d[0x3c];
  Ini_004584A0 *FUN_0091cee3_004584A0(RStr_004584A0 *p);
  void FUN_0091cde3_004584A0();
  bool FUN_0091d91c(RStr_004584A0 *sec, void *fn, void *ctx);
  __forceinline Ini_004584A0(RStr_004584A0 *p) { FUN_0091cee3_004584A0(p); }
  __forceinline ~Ini_004584A0() { FUN_0091cde3_004584A0(); } };
struct Fs_004584A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual const char *Dir(); };
extern "C" Fs_004584A0 *FUN_00913d4e_004584A0();
struct RStrT_004584A0 {
  void *vp; Str_004584A0 s; int x;
  RStr_004584A0 *FUN_00408480(const char *p);
  __forceinline ~RStrT_004584A0() { vp = &PTR_FUN_00a80810_004584A0; }
};
struct Cfg_004584A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool Get(RStr_004584A0 *key, RStr_004584A0 *val, int f); };
struct Sys_004584A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual Cfg_004584A0 *GetCfg(); };
extern "C" Sys_004584A0 *FUN_008793ec_004584A0();
extern "C" void FUN_00458100_004584A0();
extern "C" void FUN_00456ae0_004584A0();
extern "C" bool DAT_00b07efc_004584A0;
extern "C" bool DAT_00b07efd_004584A0;
struct App_004584A0 { bool LoadRegistry(); };
#pragma code_seg(".text$004584A0")
bool App_004584A0::LoadRegistry()
{
    Cfg_004584A0 *cfg;
    RStrNV_004584A0 path(FUN_00913d4e_004584A0()->Dir());
    {
        RStr_004584A0 ini__004584A0(FUN_0041e270_004584A0(FUN_0044d440_004584A0(FUN_0041e270_004584A0(path.s, "Sys"), '\\'), "Resources.ini"));
        if (FUN_00919e96_004584A0(&ini__004584A0))
        {
            Ini_004584A0 ini_004584A0(&ini__004584A0);
            RStr_004584A0 val;
            cfg = FUN_008793ec_004584A0()->GetCfg();
            char found;
            {
                RStrT_004584A0 k;
                found = cfg->Get((RStr_004584A0 *)k.FUN_00408480("packedexemplars"), &val, 1);
            }
            if (found)
            {
                val.FUN_0090eac5();
                if (FUN_00418a40_004584A0(val.s, "off"))
                    DAT_00b07efc_004584A0 = 0;
                else if (FUN_00418a40_004584A0(val.s, "on"))
                    DAT_00b07efc_004584A0 = 1;
            }
            {
                RStrT_004584A0 k;
                found = cfg->Get((RStr_004584A0 *)k.FUN_00408480("packedtextures"), &val, 1);
            }
            if (found)
            {
                val.FUN_0090eac5();
                if (FUN_00418a40_004584A0(val.s, "off"))
                    DAT_00b07efd_004584A0 = 0;
                else if (FUN_00418a40_004584A0(val.s, "on"))
                    DAT_00b07efd_004584A0 = 1;
            }
            ini_004584A0.FUN_0091d91c(&RStr_004584A0("DBSegments"), FUN_00458100_004584A0, ((char *)this - 0x2c));
            ini_004584A0.FUN_0091d91c(&RStr_004584A0("DBSegmentDirectoryFiles"), FUN_00456ae0_004584A0, ((char *)this - 0x2c));
        }
    }
    return true;
}
#pragma code_seg()







