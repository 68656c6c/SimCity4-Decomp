// flags: vc6pp
struct WF_0086A110 { unsigned short tag, ch; unsigned long rate, avg; unsigned short blk, bits, cb; };
struct GUID_0086A110 { unsigned long a; unsigned short b, c; unsigned char d[8]; };
struct BD_0086A110 { unsigned long dwSize, dwFlags, dwBytes, dwRes; WF_0086A110 *lpwfx; GUID_0086A110 guid; };
struct KS_0086A110 {
  virtual long __stdcall QI(const GUID_0086A110 &iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall Get();
  virtual long __stdcall Set();
  virtual long __stdcall QuerySupport(const GUID_0086A110 &set, unsigned long id, unsigned long *out);
};
struct SB_0086A110 {
  virtual long __stdcall QI(const GUID_0086A110 &iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};
struct DS_0086A110 {
  virtual long __stdcall QI(const GUID_0086A110 &iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall Create(const BD_0086A110 *d, SB_0086A110 **out, void *outer);
};
extern DS_0086A110 *DAT_00b50fe0_0086A110;
extern SB_0086A110 *DAT_00b52860_0086A110;
extern KS_0086A110 *DAT_00b5285c_0086A110;
extern char DAT_00b50ff9_0086A110;
extern const GUID_0086A110 DAT_00aed030_0086A110;
extern const GUID_0086A110 DAT_00ac274c_0086A110;
void G199Rel_0086A220_0086A110();
void __cdecl G199Zero_008688B0_0086A110(void *p, int n);
#pragma code_seg(".text$0086A110")
void G199C_0086A110(int arg)
{
    BD_0086A110 bd;
    WF_0086A110 wf;
    unsigned long support;
    G199Rel_0086A220_0086A110();
    G199Zero_008688B0_0086A110(&bd, sizeof(bd));
    wf.tag = 1;
    wf.ch = 1;
    wf.rate = 0x2b11;
    wf.avg = 0x5622;
    wf.blk = 2;
    wf.bits = 0x10;
    wf.cb = 0;
    bd.dwSize = sizeof(bd);
    bd.dwFlags = 0x8014;
    bd.dwBytes = 0x80;
    bd.lpwfx = &wf;
    if (DAT_00b50fe0_0086A110->Create(&bd, &DAT_00b52860_0086A110, 0) != 0)
    {
        return;
    }
    if (DAT_00b52860_0086A110->QI(DAT_00aed030_0086A110, (void **)&DAT_00b5285c_0086A110) != 0)
    {
        DAT_00b52860_0086A110->Release();
        DAT_00b52860_0086A110 = 0;
        return;
    }
    if (arg)
    {
        if (DAT_00b5285c_0086A110->QuerySupport(DAT_00ac274c_0086A110, 0, &support) == 0 && (support & 3) == 3)
        {
            DAT_00b50ff9_0086A110 = 1;
            return;
        }
    }
    if (!DAT_00b50ff9_0086A110)
    {
        G199Rel_0086A220_0086A110();
    }
}
#pragma code_seg()
// submitted: l2-a; model claude-fable-5-2
