typedef unsigned int uint; typedef unsigned unsigned short ushort; typedef unsigned char uchar;
struct I64_0080D0B0 { int lo, hi; };
struct RZStr_0080D0B0;
struct IStream_0080D0B0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10();
  virtual bool GetUint8(uchar&);   // 5
  virtual void vfn_0x18();
  virtual bool GetUint16(ushort&); // 7
  virtual void vfn_0x20();
  virtual bool GetUint32(uint&);   // 9
  virtual bool GetSint64(I64_0080D0B0&);    // 10
  virtual void vfn_0x2c();
  virtual bool GetFloat32(float&); // 12
  virtual void vfn_0x34(); virtual void vfn_0x38();
  virtual bool GetString(RZStr_0080D0B0*);  // 15
  virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual bool GetError();         // 18
};
struct StdStr_0080D0B0 { char* b; char* e; char* c; void assign(const char*, const char*, void*); __forceinline void Set(const StdStr_0080D0B0& r, void* pc) { if (&r != this) assign(r.b, r.e, pc); } };
struct RZStr_0080D0B0 { void* vt; StdStr_0080D0B0 s; int pad; };
struct Key3_0080D0B0 { int a, b, c; };
void Free(void*);
extern char vt_a80810_0080D0B0;
struct SLStr_0080D0B0 { void* vt; StdStr_0080D0B0 s; int pad; void Ctor(Key3_0080D0B0*, int); __forceinline ~SLStr_0080D0B0() { vt = &vt_a80810_0080D0B0; if (s.b) Free(s.b); } int _pad_prm[3]; };
struct Tgt_0080D0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Set(void*); };
struct Emb18_0080D0B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual Tgt_0080D0B0* Get(); };
struct Full_0080D0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void Notify(void*); };
struct Holder_0080D0B0 { char x[0x14]; int Read(IStream_0080D0B0*); };
bool ReadBool_0080D0B0(IStream_0080D0B0*, bool*);
bool GetPropertyValue_0080D0B0(Holder_0080D0B0*, uint, Key3_0080D0B0*);
void Free(void*);
extern char vt_a80810_0080D0B0;
struct OrdSub_0080D0B0 {
  void* vt;
  Holder_0080D0B0 h;
  Emb18_0080D0B0 e18;
  int p1c[2];
  bool b24; char pad_0x25[3];
  int m28[3];
  uint m34;
  RZStr_0080D0B0 s38;
  RZStr_0080D0B0 s4c;
  uint m60; float m64; int p68;
  I64_0080D0B0 m6c, m74, m7c;
  float m84; uint m88;
  bool b8c, b8d, b8e, b8f;
  int p90;
  I64_0080D0B0 m94;
  bool Read(IStream_0080D0B0* s);
};
#pragma code_seg(".text$0080D0B0")
bool OrdSub_0080D0B0::Read(IStream_0080D0B0* s)
{
    ushort ver;

    uchar c;
    s->GetUint16(ver);
    s->GetUint8(c);
    b24 = c != 0;
    s->GetUint32(m34);
    s->GetString(&s38);
    s->GetString(&s4c);
    s->GetUint32(m60);
    { float f;
    if (ver >= 4)
    {
        s->GetFloat32(f);
        m64 = f;
    }
    else
    {
        s->GetFloat32(f);
        m64 = f * 0.01f;
    } }
    s->GetSint64(m6c);
    s->GetSint64(m74);
    s->GetSint64(m7c);
    s->GetFloat32(m84);
    s->GetUint32(m88);
    s->GetUint8(c);
    b8d = c != 0;
    s->GetUint8(c);
    b8e = c != 0;
    s->GetUint8(c);
    b8f = c != 0;
    s->GetSint64(m94);
    if (2 <= ver)
    {
        ReadBool_0080D0B0(s, &b8c);
    }
    else
    {
        b8c = m34 == 0xa0d07129;
    }
    h.Read(s);
    Key3_0080D0B0 k;
    k.a = 0;
    k.b = 0;
    {
        k.c = 0;
        if (GetPropertyValue_0080D0B0(((Full_0080D0B0*)((char*)this - 4)) ? (Holder_0080D0B0*)&h : 0, 0x6a416b21, &k))
        {
            SLStr_0080D0B0 t;
            t.Ctor(&k, 1);
            if (t.s.b != t.s.e)
            {
                s38.s.Set(t.s, &c);
            }
        }
        if (GetPropertyValue_0080D0B0(((Full_0080D0B0*)((char*)this - 4)) ? (Holder_0080D0B0*)&h : 0, 0xca416b2a, &k))
        {
            SLStr_0080D0B0 t;
            t.Ctor(&k, 1);
            if (t.s.b != t.s.e)
            {
                s4c.s.Set(t.s, &c);
            }
        }
        Tgt_0080D0B0* g = e18.Get();
        if (g)
        {
            g->Set(m28);
        }
        ((Full_0080D0B0*)((char*)this - 4))->Notify(m28);
    }
    return !s->GetError();
}

#pragma code_seg()


