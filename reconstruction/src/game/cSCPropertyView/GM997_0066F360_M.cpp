typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
int __cdecl FUN_009ef61d(int);
extern int PTR_FUN_00a80810;
struct Key { uint t, g, i; };
struct KeyS { uint g, t, i; };
struct SS {
  char* b; char* e; char* c; int pad[2];
  void FUN_00408be0(const SS& s, int pos, int n);
  void FUN_00414250();
  __forceinline ~SS() { FUN_00414250(); }
};
struct RZStr {
  void* vt; char* b; char* e; char* c; uint x;
  __forceinline RZStr() { b = 0; e = 0; c = 0; char* p = (char*)RZSTLAlloc(8); b = p; e = p; c = p + 8; *p = 0; vt = &PTR_FUN_00a80810; x = 0; }
  __forceinline ~RZStr() { vt = &PTR_FUN_00a80810; if (b) RZSTLFree(b); }
  int FUN_0090e4b6();
  const char* FUN_009d7e63();
  SS FUN_0090f4b3(int n);
};
struct Out {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Set(const void*);
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void __cdecl Printf(const char*, ...); };
struct P { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual bool Get(Key*, RZStr*); };
struct Res { virtual bool QI(uint, void**); virtual void vfn_0x04(); virtual void Release(); };
struct Src { V64 V16 V16 V4 V1 V1 V1 virtual KeyS* GetKey(); };
struct RM {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool Get(uint, Res**); };
extern RM* DAT_00b43ca8;
#pragma code_seg(".text$0066F360")
void __cdecl getFilenameFromKey(Out* out, Src* p)
{
    RM* rm = DAT_00b43ca8;
    Key key;
    key.t = 0;
    key.g = 0;
    key.i = 0;
    KeyS* k = p->GetKey();
    key.g = k->g;
    key.t = k->t;
    key.i = k->i;
    Res* res = 0;
    if (rm->Get(key.g, &res))
    {
        P* q = 0;
        if (res->QI(0x856c8cf7, (void**)&q))
        {
            RZStr s;
            if (q->Get(&key, &s))
            {
                q->Release();
                int n = s.FUN_0090e4b6();
                bool dig = false; // KEEP-WORSE
                if (n > 0)
                {
                    dig = FUN_009ef61d(*s.FUN_009d7e63()) != 0;
                }
                if (n > 9 && dig)
                {
                    SS r;
                    r.FUN_00408be0(s.FUN_0090f4b3(n - 9), 0, -1);
                    out->Set(&r);
                }
                else
                {
                    out->Set(&s);
                }
            }
            else
            {
                out->Printf("Missing Res Key: G:%08X T:%08X I:%08X", key.g, key.t, key.i);
            }
        }
        else
        {
            out->Printf("G:%08X T:%08X I:%08X", key.g, key.t, key.i);
        }
        res->Release();
    }
}
#pragma code_seg()






